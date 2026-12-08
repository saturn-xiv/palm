#include "camellia/cache.hpp"
void camellia::redis::Standalone::set(const std::string& key,
                                      const std::string& value,
                                      const std::chrono::seconds& ttl) const {
  this->_client->set(this->key(key), value, ttl);
}
std::optional<std::string> camellia::redis::Standalone::get(
    const std::string& key) const {
  return this->_client->get(this->key(key));
}
camellia::redis::Standalone::Standalone(const std::string& host, uint16_t port,
                                        uint8_t db, size_t pool_size,
                                        std::optional<std::string> namespace_)
    : camellia::Cache(namespace_) {
  sw::redis::ConnectionOptions connection_options;
  connection_options.host = host;
  connection_options.port = port;
  connection_options.db = db;
  connection_options.socket_timeout = std::chrono::milliseconds(200);

  sw::redis::ConnectionPoolOptions pool_options;
  pool_options.size = pool_size;
  pool_options.wait_timeout = std::chrono::milliseconds(100);
  pool_options.connection_lifetime = std::chrono::minutes(10);

  this->_client =
      std::make_unique<sw::redis::Redis>(connection_options, pool_options);
}

void camellia::redis::Cluster::set(const std::string& key,
                                   const std::string& value,
                                   const std::chrono::seconds& ttl) const {
  this->_client->set(this->key(key), value, ttl);
}
std::optional<std::string> camellia::redis::Cluster::get(
    const std::string& key) const {
  return this->_client->get(this->key(key));
}

camellia::redis::Cluster::Cluster(const std::string& host, uint16_t port,
                                  size_t pool_size,
                                  std::optional<std::string> namespace_)
    : camellia::Cache(namespace_) {
  sw::redis::ConnectionOptions connection_options;
  connection_options.host = host;
  connection_options.port = port;
  connection_options.socket_timeout = std::chrono::milliseconds(200);

  sw::redis::ConnectionPoolOptions pool_options;
  pool_options.size = pool_size;
  pool_options.wait_timeout = std::chrono::milliseconds(100);
  pool_options.connection_lifetime = std::chrono::minutes(10);

  this->_client = std::make_unique<sw::redis::RedisCluster>(connection_options,
                                                            pool_options);
}
