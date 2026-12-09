#include "camellia/cache.hpp"

#include <spdlog/spdlog.h>

std::shared_ptr<camellia::redis::Client<sw::redis::Redis>>
camellia::redis::standalone(const std::string& host, uint16_t port, uint8_t db,
                            size_t pool_size,
                            std::optional<std::string> namespace_) {
  spdlog::debug("connect to redis://{}:{}/{}", host, port, db);

  sw::redis::ConnectionOptions connection_options;
  connection_options.host = host;
  connection_options.port = port;
  connection_options.db = db;
  connection_options.socket_timeout = std::chrono::milliseconds(200);

  sw::redis::ConnectionPoolOptions pool_options;
  pool_options.size = pool_size;
  pool_options.wait_timeout = std::chrono::milliseconds(100);
  pool_options.connection_lifetime = std::chrono::minutes(10);

  return std::make_shared<camellia::redis::Client<sw::redis::Redis>>(
      connection_options, pool_options, namespace_);
}

std::shared_ptr<camellia::redis::Client<sw::redis::Redis>>
camellia::redis::standalone(const toml::table& config) {
  const std::string host =
      config["host"].value<std::string>().value_or("127.0.0.1");
  const uint16_t port = config["port"].value<uint16_t>().value_or(6379);
  const uint8_t db = config["db"].value<uint8_t>().value_or(0);
  const size_t pool_size = config["pool-size"].value<uint16_t>().value_or(32);
  const std::optional<std::string> namespace_ =
      config["namespace"].value<std::string>();
  return camellia::redis::standalone(host, port, db, pool_size, namespace_);
}

std::shared_ptr<camellia::redis::Client<sw::redis::RedisCluster>>
camellia::redis::cluster(const std::string& host, uint16_t port,
                         size_t pool_size,
                         std::optional<std::string> namespace_) {
  spdlog::debug("connect to redis://{}:{}", host, port);

  sw::redis::ConnectionOptions connection_options;
  connection_options.host = host;
  connection_options.port = port;
  connection_options.socket_timeout = std::chrono::milliseconds(200);

  sw::redis::ConnectionPoolOptions pool_options;
  pool_options.size = pool_size;
  pool_options.wait_timeout = std::chrono::milliseconds(100);
  pool_options.connection_lifetime = std::chrono::minutes(10);

  return std::make_shared<camellia::redis::Client<sw::redis::RedisCluster>>(
      connection_options, pool_options, namespace_);
}

std::shared_ptr<camellia::redis::Client<sw::redis::RedisCluster>>
camellia::redis::cluster(const toml::table& config) {
  const std::string host =
      config["host"].value<std::string>().value_or("127.0.0.1");
  const uint16_t port = config["port"].value<uint16_t>().value_or(6379);
  const size_t pool_size = config["pool-size"].value<uint16_t>().value_or(32);
  const std::optional<std::string> namespace_ =
      config["namespace"].value<std::string>();
  return camellia::redis::cluster(host, port, pool_size, namespace_);
}
