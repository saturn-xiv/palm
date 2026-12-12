#pragma once

#include "camellia/env.hpp"
#include "camellia/mime.hpp"

#include <chrono>
#include <cstdint>
#include <expected>
#include <format>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <tuple>
#include <vector>

#include <boost/exception/diagnostic_information.hpp>
#include <boost/type_index.hpp>

#include <google/protobuf/message.h>
#include <rabbitmq-c/amqp.h>
#include <rabbitmq-c/tcp_socket.h>
#include <toml++/toml.hpp>

namespace camellia {
namespace queue {
class Consumer {
 public:
  virtual std::string name() const = 0;
  virtual void handle(const std::string& message_id,
                      const std::optional<std::string> reply_to,
                      const std::string& content_type,
                      const std::vector<uint8_t>& body) const = 0;
};
}  // namespace queue

namespace rabbitmq {
struct ConnectionDeleter {
  void operator()(amqp_connection_state_t con) const noexcept {
    if (con) {
      amqp_channel_close(con, 1, AMQP_REPLY_SUCCESS);
      amqp_connection_close(con, AMQP_REPLY_SUCCESS);
      amqp_destroy_connection(con);
    }
  }
};

using Connection =
    std::unique_ptr<std::remove_pointer_t<amqp_connection_state_t>,
                    ConnectionDeleter>;

class Client {
 public:
  inline static const std::string FANOUT = "fanout";
  static std::expected<Client, std::string> open(const toml::table& config);
  static std::expected<Client, std::string> open(
      const std::string& host, uint16_t port, const std::string& user,
      const std::string& password, const std::string& virtual_host);

  std::expected<void, std::string> declare_exchange(const std::string& name,
                                                    const std::string type);
  std::expected<void, std::string> declare_queue(const std::string& name);
  std::expected<std::string, std::string> declare_queue();
  std::expected<void, std::string> bind(const std::string& queue,
                                        const std::string& exchange,
                                        const std::string& routing_key);

  std::expected<void, std::string> publish(
      const std::string& exchange, const std::string& routing_key,
      const std::string& message_id, const std::optional<std::string> reply_to,
      const std::string& content_type, const std::vector<uint8_t>& body);

  template <std::derived_from<google::protobuf::Message> T>
  std::expected<void, std::string> publish(
      const std::string& exchange, const std::string& routing_key,
      const std::string& message_id, const std::optional<std::string> reply_to,
      const T& message) {
    const size_t len = message.ByteSizeLong();
    std::vector<uint8_t> buf(len);
    if (!message.SerializeToArray(buf.data(), static_cast<int>(len))) {
      return std::unexpected(
          std::format("failed to serialize message {}",
                      boost::typeindex::type_id_with_cvr<T>().pretty_name()));
    }
    return this->publish(exchange, routing_key, message_id, reply_to,
                         camellia::http::content_type::APPLICATION_PROTOBUF,
                         buf);
  }

  template <typename T>
  void consume(const std::string& queue, const T& consumer, bool exclusive) {
    const std::string name = consumer.name();
    spdlog::info("start consumer {} for queue {}", name, queue);
    while (!camellia::is_stopped()) {
      auto res = this->consume(queue, exclusive);
      if (!res) {
        spdlog::error("{}", res.error());
        continue;
      }
      auto [message_id, reply_to, content_type, payload] = *res;
      spdlog::info("receive message ({}, {}) from {}", message_id, content_type,
                   queue);
      try {
        consumer.handle(message_id, reply_to, content_type, payload);
      } catch (const std::exception& ex) {
        spdlog::error("{}", ex.what());
      } catch (...) {
        spdlog::error(boost::current_exception_diagnostic_information());
      }
    }
  }

 private:
  explicit Client(Connection connection) : _connection(std::move(connection)) {}

  std::expected<std::tuple<std::string, std::optional<std::string>, std::string,
                           std::vector<uint8_t>>,
                std::string>
  consume(const std::string& queue, bool exclusive);

  Connection _connection;
  static constexpr amqp_channel_t _channel = 1;
};

}  // namespace rabbitmq
}  // namespace camellia
