#pragma once

#include <cstdint>
#include <filesystem>
#include <format>
#include <string>

#include <grpcpp/grpcpp.h>
#include <spdlog/spdlog.h>

namespace camellia {
inline bool is_stopped() {
  const bool ok = std::filesystem::is_regular_file(".stopped");
  if (ok) {
    spdlog::warn("stopped file exists");
  }
  return ok;
}
bool init(bool debug);
bool permission(const std::filesystem::path& file);

namespace grpc {
class Client {
 public:
  Client(const std::string& host, uint16_t port) : _host(host), _port(port) {}
  inline std::shared_ptr<::grpc::Channel> open() const {
    const std::string target = std::format("{}:{}", this->_host, this->_port);
    spdlog::debug("connect to {}", target);
    return ::grpc::CreateChannel(target, ::grpc::InsecureChannelCredentials());
  }

 private:
  std::string _host;
  uint16_t _port;
};
}  // namespace grpc
}  // namespace camellia
