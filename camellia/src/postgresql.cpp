#include "camellia/db.hpp"

#include <spdlog/spdlog.h>

std::shared_ptr<camellia::postgresql::Pool> camellia::postgresql::open(
    const std::string& host, uint16_t port, const std::string& user,
    const std::optional<std::string> password, const std::string& db_name,
    size_t pool_size) {
  spdlog::debug("open postgresql://{}@{}:{}/{}", user, host, port, db_name);
  const std::string url = std::format(
      "host={} port={} dbname={} user={} password={} sslmode=disable", host,
      port, db_name, user, password.value_or(""));
  return std::make_shared<camellia::postgresql::Pool>(url, pool_size);
}

std::shared_ptr<camellia::postgresql::Pool> camellia::postgresql::open(
    const toml::table& config) {
  const std::string host =
      config["host"].value<std::string>().value_or("127.0.0.1");
  const uint16_t port = config["port"].value<uint16_t>().value_or(5432);
  const std::string user =
      config["user"].value<std::string>().value_or("postgres");

  const auto db_name_ = config["db-name"].value<std::string>();
  if (!db_name_.has_value()) {
    spdlog::warn("couldn't found 'db-name' field");
    return nullptr;
  }
  const std::string db_name = db_name_.value();

  const std::optional<std::string> password =
      config["password"].value<std::string>();

  const size_t pool_size = config["pool-size"].value<uint16_t>().value_or(32);

  return camellia::postgresql::open(host, port, user, password, db_name,
                                    pool_size);
}
