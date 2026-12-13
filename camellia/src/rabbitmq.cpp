#include "camellia/queue.hpp"

inline static amqp_boolean_t to_amqp_boolean(bool b) { return b ? 1 : 0; }

inline static amqp_bytes_t to_amqp_bytes(std::string_view str) {
  return amqp_bytes_t{.len = str.size(),
                      .bytes = const_cast<char*>(str.data())};
}

inline static amqp_bytes_t to_amqp_bytes(const std::vector<uint8_t>& buf) {
  return amqp_bytes_t{
      .len = buf.size(),
      .bytes = const_cast<void*>(static_cast<const void*>(buf.data()))};
}

inline static std::string_view to_string(amqp_bytes_t bytes) {
  return {static_cast<const char*>(bytes.bytes), bytes.len};
}

std::vector<uint8_t> to_vector(const amqp_bytes_t& bytes) {
  if (bytes.bytes == nullptr || bytes.len == 0) {
    return {};
  }
  const auto* begin = static_cast<const uint8_t*>(bytes.bytes);
  return std::vector<uint8_t>(begin, begin + bytes.len);
}

inline static std::expected<void, std::string> check_rpc_reply(
    amqp_rpc_reply_t reply, std::string_view context) {
  switch (reply.reply_type) {
    case AMQP_RESPONSE_NORMAL:
      return {};
    case AMQP_RESPONSE_NONE:
      return std::unexpected(
          std::format("{}: missing RPC reply type", context));
    case AMQP_RESPONSE_LIBRARY_EXCEPTION:
      return std::unexpected(std::format(
          "{}: {}", context, amqp_error_string2(reply.library_error)));
    case AMQP_RESPONSE_SERVER_EXCEPTION:
      if (reply.reply.id == AMQP_CONNECTION_CLOSE_METHOD) {
        amqp_connection_close_t* it =
            (amqp_connection_close_t*)reply.reply.decoded;
        return std::unexpected(std::format("Server connection error({}) {}",
                                           it->reply_code,
                                           to_string(it->reply_text)));
      }
      return std::unexpected(std::format(
          "{}: server exception (method id: {:#x})", context, reply.reply.id));
  }
  return std::unexpected(std::format("{}: unknown error", context));
}

std::expected<std::tuple<std::string, std::optional<std::string>, std::string,
                         std::vector<uint8_t>>,
              std::string>
camellia::rabbitmq::Client::consume(const std::string& queue, bool exclusive) {
  amqp_basic_consume(_connection.get(), _channel, to_amqp_bytes(queue),
                     amqp_empty_bytes, 0, 1, to_amqp_boolean(exclusive),
                     amqp_empty_table);
  {
    auto res =
        check_rpc_reply(amqp_get_rpc_reply(_connection.get()), "Basic consume");
    if (!res) {
      return std::unexpected(res.error());
    }
  }

  amqp_envelope_t envelope{};
  amqp_maybe_release_buffers(_connection.get());

  {
    auto res = check_rpc_reply(
        amqp_consume_message(_connection.get(), &envelope, nullptr, 0),
        "Consume message");
    if (!res) {
      return std::unexpected(res.error());
    }
  }

  if (!(envelope.message.properties._flags & AMQP_BASIC_MESSAGE_ID_FLAG)) {
    amqp_destroy_envelope(&envelope);
    return std::unexpected("invalid message-id header");
  }
  std::string message_id(to_string(envelope.message.properties.message_id));

  if (!(envelope.message.properties._flags & AMQP_BASIC_CONTENT_TYPE_FLAG)) {
    amqp_destroy_envelope(&envelope);
    return std::unexpected("invalid content-type header");
  }
  std::string content_type(to_string(envelope.message.properties.content_type));

  std::optional<std::string> reply_to;
  if (envelope.message.properties._flags & AMQP_BASIC_REPLY_TO_FLAG) {
    reply_to = to_string(envelope.message.properties.reply_to);
  }

  const std::vector<uint8_t> payload(to_vector(envelope.message.body));

  amqp_destroy_envelope(&envelope);

  return std::make_tuple(message_id, reply_to, content_type, payload);
}

std::expected<void, std::string> camellia::rabbitmq::Client::publish(
    const std::string& exchange, const std::string& routing_key,
    const std::string& message_id, const std::optional<std::string> reply_to,
    const std::string& content_type, const std::vector<uint8_t>& body) {
  spdlog::info("publish message ({},{}) to ({}, {})", message_id, content_type,
               exchange, routing_key);
  amqp_basic_properties_t props{};
  props._flags = AMQP_BASIC_CONTENT_TYPE_FLAG | AMQP_BASIC_DELIVERY_MODE_FLAG |
                 AMQP_BASIC_MESSAGE_ID_FLAG;
  if (reply_to.has_value()) {
    props._flags = props._flags | AMQP_BASIC_REPLY_TO_FLAG;
    props.reply_to = to_amqp_bytes(reply_to.value());
  }
  props.content_type = to_amqp_bytes(content_type);
  props.message_id = to_amqp_bytes(message_id);
  props.delivery_mode = 2;

  int status = amqp_basic_publish(
      _connection.get(), _channel, to_amqp_bytes(exchange),
      to_amqp_bytes(routing_key), 0, 0, &props, to_amqp_bytes(body));

  if (status != AMQP_STATUS_OK) {
    return std::unexpected(
        std::format("Publish failed: {}", amqp_error_string2(status)));
  }
  return {};
}

std::expected<void, std::string> camellia::rabbitmq::Client::bind(
    const std::string& queue, const std::string& exchange,
    const std::string& routing_key) {
  amqp_queue_bind(_connection.get(), _channel, to_amqp_bytes(queue),
                  to_amqp_bytes(exchange), to_amqp_bytes(routing_key),
                  amqp_empty_table);
  return check_rpc_reply(amqp_get_rpc_reply(_connection.get()), "Bind");
}

std::expected<void, std::string> camellia::rabbitmq::Client::declare_exchange(
    const std::string& name, const std::string type) {
  spdlog::debug("declare exchange ({},{})", name, type);
  amqp_exchange_declare(_connection.get(), _channel, to_amqp_bytes(name),
                        to_amqp_bytes(type), 0, 1, 0, 0, amqp_empty_table);
  return check_rpc_reply(amqp_get_rpc_reply(_connection.get()),
                         "Declare exchange");
}

std::expected<std::string, std::string>
camellia::rabbitmq::Client::declare_queue() {
  spdlog::debug("declare an anonymous queue");
  amqp_queue_declare_ok_t* res =
      amqp_queue_declare(_connection.get(), _channel, amqp_empty_bytes, 0, 0, 1,
                         1, amqp_empty_table);
  {
    auto reply =
        check_rpc_reply(amqp_get_rpc_reply(_connection.get()), "Declare queue");
    if (!reply) {
      return std::unexpected(reply.error());
    }
  }
  return std::string(to_string(res->queue));
}

std::expected<void, std::string> camellia::rabbitmq::Client::declare_queue(
    const std::string& name) {
  spdlog::debug("declare queue {}", name);
  amqp_queue_declare(_connection.get(), _channel, to_amqp_bytes(name), 0, 1, 0,
                     0, amqp_empty_table);
  return check_rpc_reply(amqp_get_rpc_reply(_connection.get()),
                         "Declare queue");
}

std::expected<camellia::rabbitmq::Client, std::string>
camellia::rabbitmq::Client::open(const std::string& host, uint16_t port,
                                 const std::string& user,
                                 const std::string& password,
                                 const std::string& virtual_host) {
  spdlog::debug("connect rabbitmq://{}@{}:{}/{}", user, host, port,
                virtual_host);
  Connection con(amqp_new_connection());
  if (!con) {
    return std::unexpected("Failed to allocate AMQP connection");
  }

  amqp_socket_t* socket = amqp_tcp_socket_new(con.get());
  if (!socket) {
    return std::unexpected("Failed to create TCP socket");
  }

  {
    int status = amqp_socket_open(socket, host.data(), port);
    if (status != AMQP_STATUS_OK) {
      return std::unexpected(
          std::format("Socket open failed: {}", amqp_error_string2(status)));
    }
  }

  {
    auto res = check_rpc_reply(
        amqp_login(con.get(), virtual_host.data(), 0, 131072, 0,
                   AMQP_SASL_METHOD_PLAIN, user.data(), password.data()),
        "Login");
    if (!res) {
      return std::unexpected(res.error());
    }
  }

  amqp_channel_open(con.get(), _channel);
  {
    auto res = check_rpc_reply(amqp_get_rpc_reply(con.get()), "Open channel");
    if (!res) {
      return std::unexpected(res.error());
    }
  }

  return Client(std::move(con));
}

std::expected<camellia::rabbitmq::Client, std::string>
camellia::rabbitmq::Client::open(const toml::table& config) {
  const std::string host =
      config["host"].value<std::string>().value_or("127.0.0.1");
  const uint16_t port = config["port"].value<uint16_t>().value_or(5672);
  const std::string user =
      config["user"].value<std::string>().value_or("guest");
  const std::string password =
      config["password"].value<std::string>().value_or("guest");

  const auto virtual_host = config["virtual-host"].value<std::string>();
  if (!virtual_host.has_value()) {
    return std::unexpected("couldn't found 'virtual-host' field");
  }
  return camellia::rabbitmq::Client::open(host, port, user, password,
                                          virtual_host.value());
}
