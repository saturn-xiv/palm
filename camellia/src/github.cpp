#include "camellia/github.hpp"
#include "camellia/hmac.hpp"

#include <spdlog/spdlog.h>

camellia::github::webhook::Header::Header(const httplib::Request& req)
    : hook_id(req.get_header_value("X-GitHub-Hook-ID")),
      delivery(req.get_header_value("X-GitHub-Delivery")),
      event(req.get_header_value("X-GitHub-Event")),
      signature(req.get_header_value("X-Hub-Signature")),
      signature256(req.get_header_value("X-Hub-Signature-256")),
      user_agent(req.get_header_value("User-Agent")),
      installation_target_type(
          req.get_header_value("X-GitHub-Hook-Installation-Target-Type")),
      installation_target_id(
          req.get_header_value("X-GitHub-Hook-Installation-Target-ID")) {}

bool camellia::github::webhook::Header::verify(const std::string& key,
                                               const std::string& body) const {
  return camellia::hmac256::compute(key, body).value() == this->signature256;
}
