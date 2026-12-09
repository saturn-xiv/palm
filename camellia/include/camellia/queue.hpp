#pragma once

#include <chrono>
#include <cstdint>
#include <format>
#include <memory>
#include <optional>
#include <string>

namespace camellia {
class QueueConsumer {};
namespace rabbitmq {
class Node {
  Node(const std::string& host, uint16_t port, const std::string& user,
       const std::string& password, const std::string& virtual_host);
  ~Node();

 private:
};
}  // namespace rabbitmq
}  // namespace camellia
