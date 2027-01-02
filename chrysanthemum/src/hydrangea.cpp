#include "chrysanthemum/hydrangea.hpp"
#include "camellia/http.hpp"

chrysanthemum::hydrangea::Webhook::Job::Job(const toml::table& config)
    : version(config["version"].value<std::string>().value()),
      summary(config["summary"].value<std::string>().value_or("")),
      secret(config["secret"].value<std::string>().value()),
      script(config["script"].value<std::string>().value()) {}

chrysanthemum::hydrangea::Webhook::Webhook(
    std::shared_ptr<camellia::postgresql::Pool> db, const toml::table& config)
    : _db(db),
      _working_dir(
          config["working-dir"].value<std::string>().value_or("webhooks/run")) {
  if (const toml::array* cc = config["cc"].as_array()) {
    for (const toml::node& node : *cc) {
      if (auto it = node.value<std::string>()) {
        this->_cc.insert(*it);
      }
    }
    spdlog::debug("load webhook cc: {}", this->_cc);
  }

  if (const toml::array* bcc = config["bcc"].as_array()) {
    for (const toml::node& node : *bcc) {
      if (auto it = node.value<std::string>()) {
        this->_bcc.insert(*it);
      }
    }
    spdlog::debug("load webhook bcc: {}", this->_bcc);
  }

  if (const toml::table* jobs = config["jobs"].as_table()) {
    for (const auto& [key, val] : *jobs) {
      const auto id = key.str();
      if (const toml::table* it = val.as_table()) {
        chrysanthemum::hydrangea::Webhook::Job job(*it);
        this->_jobs.emplace(id, job);
        spdlog::debug("load webhook job {} {}", id, job.version);
      }
    }
  }
}

int chrysanthemum::hydrangea::Webhook::github(
    const toml::table& rabbitmq, const std::string& name,
    const httplib::Request& request) const {
  camellia::Session ss(request);
  camellia::github::webhook::Header header(request);
  spdlog::info("receive github webhook {} {} {}", header.hook_id, header.event,
               header.delivery);
  return this->execute(rabbitmq, ss.client_ip.value_or(""), name, header,
                       request.body);
}

int chrysanthemum::hydrangea::Webhook::gogs(
    const toml::table& rabbitmq, const std::string& name,
    const httplib::Request& request) const {
  camellia::Session ss(request);
  camellia::gogs::webhook::Header header(request);
  spdlog::info("receive gogs webhook {} {}", header.event, header.delivery);
  return this->execute(rabbitmq, name, ss.client_ip.value_or(""), header,
                       request.body);
}
