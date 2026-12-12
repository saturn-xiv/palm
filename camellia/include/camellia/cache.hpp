#pragma once

#include <chrono>
#include <cstdint>
#include <expected>
#include <format>
#include <memory>
#include <optional>
#include <string>

#include <boost/type_index.hpp>

#include <google/protobuf/message.h>
#include <sw/redis++/redis++.h>
#include <toml++/toml.hpp>

namespace camellia {

namespace redis {

template <typename T>
class Client {
 public:
  Client(const sw::redis::ConnectionOptions& connection_options,
         const sw::redis::ConnectionPoolOptions& pool_options,
         std::optional<std::string> namespace_)
      : _client(connection_options, pool_options), _namespace(namespace_) {}

  inline void set(const std::string& key, const std::string& value,
                  const std::chrono::seconds& ttl) {
    this->_client.set(this->key(key), value, ttl);
  }
  template <std::derived_from<google::protobuf::Message> M>
  std::expected<void, std::string> set(const std::string& key, const M& message,
                                       const std::chrono::seconds& ttl) {
    std::string it;
    if (!message.SerializeToString(&it)) {
      return std::unexpected(
          std::format("failed to serialize message {}",
                      boost::typeindex::type_id_with_cvr<M>().pretty_name()));
    }
    this->set(key, it, ttl);
    return {};
  }
  inline std::optional<std::string> get(const std::string& key) {
    return this->_client.get(this->key(key));
  }
  template <std::derived_from<google::protobuf::Message> M>
  std::expected<M, std::string> get(const std::string& key) {
    auto it = this->get(key);
    if (!it) {
      return std::unexpected(std::format("failed fetch {}", key));
    }
    M msg;
    if (!msg.ParseFromString(it.value())) {
      return std::unexpected(
          std::format("failed to deserialize message {}",
                      boost::typeindex::type_id_with_cvr<T>().pretty_name()));
    }
    return msg;
  }

 private:
  inline std::string key(const std::string& key) const {
    if (this->_namespace.has_value()) {
      const std::string it =
          std::format("{}://{}", this->_namespace.value(), key);
      return it;
    }
    return key;
  }

  T _client;
  std::optional<std::string> _namespace;
};

std::shared_ptr<Client<sw::redis::Redis>> standalone(
    const std::string& host, uint16_t port, uint8_t db, size_t pool_size,
    std::optional<std::string> namespace_);
std::shared_ptr<Client<sw::redis::Redis>> standalone(const toml::table& config);

std::shared_ptr<Client<sw::redis::RedisCluster>> cluster(
    const std::string& host, uint16_t port, size_t pool_size,
    std::optional<std::string> namespace_);
std::shared_ptr<Client<sw::redis::RedisCluster>> cluster(
    const toml::table& config);

}  // namespace redis
}  // namespace camellia
