#include "chrysanthemum/hydrangea.hpp"

chrysanthemum::hydrangea::Webhook::Webhook(const toml::table& config) {
  // TODO
}

int chrysanthemum::hydrangea::Webhook::github(
    const toml::table& rabbitmq, const std::string& id,
    const httplib::Request& request) const {
  camellia::github::webhook::Header header(request);
  spdlog::info("receive github webhook {} {} {}", header.hook_id, header.event,
               header.delivery);
  return this->execute(rabbitmq, id, header, request.body);
}

int chrysanthemum::hydrangea::Webhook::gogs(
    const toml::table& rabbitmq, const std::string& id,
    const httplib::Request& request) const {
  camellia::gogs::webhook::Header header(request);
  spdlog::info("receive gogs webhook {} {}", header.event, header.delivery);
  return this->execute(rabbitmq, id, header, request.body);
}
