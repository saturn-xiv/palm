#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers.hpp>
#include <catch2/matchers/catch_matchers_vector.hpp>

#include "camellia/http.hpp"
#include "camellia/queue.hpp"
#include "camellia/random.hpp"

#include <print>

class EchoConsumer : public camellia::queue::Consumer {
 public:
  std::string name() const override { return "echo.palm.catch2"; }
  void handle(const std::string& message_id,
              const std::optional<std::string> reply_to,
              const std::string& content_type,
              const std::vector<uint8_t>& body) const override {
    spdlog::info("call {}", __PRETTY_FUNCTION__);
    std::string msg(body.begin(), body.end());
    std::println("{}", msg);
  }
};

static std::expected<camellia::rabbitmq::Client, std::string> open_rabbitmq() {
  return camellia::rabbitmq::Client::open("127.0.0.1", 5672, "www", "change-me",
                                          "palm.testing");
}

static void send_message(camellia::rabbitmq::Client& client,
                         const std::string& exchange,
                         const std::string& routing_key) {
  for (auto i = 1; i < 10; i++) {
    const std::string msg = std::format("Hello, Palm!({})", i);
    const std::vector<uint8_t> payload(msg.begin(), msg.end());
    const auto res =
        client.publish(exchange, routing_key, camellia::uuid(), std::nullopt,
                       camellia::http::content_type::TEXT_PLAIN_UTF8, payload);
    REQUIRE(res.has_value());
  }
}

#define PALM_CAMELLIA_PRODUCER_QUEUE "echo.q.c.202612091655"
#define PALM_CAMELLIA_PUBLISHER_EXCHANGE "echo.e.p.202612091714"

// https://www.rabbitmq.com/tutorials/tutorial-one-python#sending
TEST_CASE("RabbitMQ", "[producer]") {
  auto client = open_rabbitmq();
  REQUIRE(client.has_value());
  send_message(*client, "", PALM_CAMELLIA_PRODUCER_QUEUE);
}

TEST_CASE("RabbitMQ", "[consumer]") {
  auto client = open_rabbitmq();
  REQUIRE(client.has_value());
  {
    const auto res =
        client->declare_queue(PALM_CAMELLIA_PRODUCER_QUEUE, true, false, false);
    REQUIRE(res.has_value());
  }
  EchoConsumer consumer;
  client->consume(PALM_CAMELLIA_PRODUCER_QUEUE, consumer, false);
}

TEST_CASE("RabbitMQ", "[publisher]") {
  auto client = open_rabbitmq();
  REQUIRE(client.has_value());
  send_message(*client, PALM_CAMELLIA_PUBLISHER_EXCHANGE, "");
}
/*
FIXME
sudo rabbitmqctl list_vhosts
sudo rabbitmqctl list_bindings --vhost palm.testing
sudo rabbitmqctl list_queues --vhost palm.testing
sudo rabbitmqctl list_exchanges --vhost palm.testing
*/
TEST_CASE("RabbitMQ", "[subscriber]") {
  const std::string queue = "echo.q.s.202612091715";
  auto client = open_rabbitmq();
  REQUIRE(client.has_value());
  {
    const auto res = client->declare_exchange(
        PALM_CAMELLIA_PUBLISHER_EXCHANGE, camellia::rabbitmq::Client::FANOUT,
        true, false);
    if (!res) {
      std::println("declare exchange ({}, {}): {}",
                   PALM_CAMELLIA_PUBLISHER_EXCHANGE,
                   camellia::rabbitmq::Client::FANOUT, res.error());
    }
    REQUIRE(res.has_value());
  }
  {
    const auto res = client->declare_queue(queue, true, false, false);
    if (!res) {
      std::println("declare queue {}: {}", queue, res.error());
    }
    REQUIRE(res.has_value());
  }

  {
    const auto res = client->bind(queue, PALM_CAMELLIA_PUBLISHER_EXCHANGE, "");
    if (!res) {
      std::println("bind exchange ({},{}): {}", queue,
                   PALM_CAMELLIA_PUBLISHER_EXCHANGE, res.error());
    }
    REQUIRE(res.has_value());
  }
  EchoConsumer consumer;
  client->consume(queue, consumer, false);
}
