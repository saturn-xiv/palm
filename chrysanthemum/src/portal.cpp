#include "chrysanthemum/portal.hpp"
#include "palm/version.hpp"

#include <format>

std::shared_ptr<camellia::redis::Client<sw::redis::Redis>>
chrysanthemum::portal::env::redis(const toml::table& config) {
  auto it = config["redis"].as_table();
  if (it == nullptr) {
    spdlog::warn("couldn't fround redis field");
    return nullptr;
  }
  return camellia::redis::standalone(*it);
}

void chrysanthemum::portal::env::postgresql(const toml::table& config) {
  // TODO
}
void chrysanthemum::portal::env::rabbitmq(const toml::table& config) {
  // TODO
}
void chrysanthemum::portal::env::seaweedfs(const toml::table& config) {
  // TODO
}
void chrysanthemum::portal::env::opensearch(const toml::table& config) {
  // TODO
}

std::string chrysanthemum::version() {
  const std::string it =
      std::format("{}({})", palm::GIT_VERSION, palm::BUILD_TIME);
  return it;
}
