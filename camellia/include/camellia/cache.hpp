#pragma once

#include <chrono>
#include <cstdint>
#include <format>
#include <memory>
#include <optional>
#include <string>

#include <sw/redis++/redis++.h>

namespace camellia {
class Cache {
 public:
  Cache(std::optional<std::string> namespace_) : _namespace(namespace_) {}
  virtual void set(const std::string& key, const std::string& value,
                   const std::chrono::seconds& ttl) const = 0;
  virtual std::optional<std::string> get(const std::string& key) const = 0;

 protected:
  inline std::string key(const std::string& key) const {
    if (this->_namespace.has_value()) {
      const std::string it =
          std::format("{}://{}", this->_namespace.value(), key);
      return it;
    }
    return key;
  }

  std::optional<std::string> _namespace;
};
namespace redis {
class Standalone : public camellia::Cache {
 public:
  Standalone(const std::string& host, uint16_t port, uint8_t db,
             size_t pool_size, std::optional<std::string> namespace_);

  void set(const std::string& key, const std::string& value,
           const std::chrono::seconds& ttl) const override;
  std::optional<std::string> get(const std::string& key) const override;

 private:
  std::unique_ptr<sw::redis::Redis> _client;
};
class Cluster : public camellia::Cache {
 public:
  Cluster(const std::string& host, uint16_t port, size_t pool_size,
          std::optional<std::string> namespace_);

  void set(const std::string& key, const std::string& value,
           const std::chrono::seconds& ttl) const override;
  std::optional<std::string> get(const std::string& key) const override;

 private:
  std::unique_ptr<sw::redis::RedisCluster> _client;
};
}  // namespace redis
}  // namespace camellia
