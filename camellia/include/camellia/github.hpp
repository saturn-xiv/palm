#pragma once

#include <httplib.h>
#include <nlohmann/json.hpp>

namespace camellia {

// https://docs.github.com/en/webhooks/using-webhooks/creating-webhooks#creating-a-repository-webhook
// https://docs.github.com/en/webhooks/using-webhooks/validating-webhook-deliveries#validating-webhook-deliveries
// https://docs.github.com/en/webhooks/webhook-events-and-payloads#delivery-headers
namespace github {
namespace webhook {
struct Header {
  Header(const httplib::Request& request);
  bool verify(const std::string& key, const std::string& body) const;

  std::string hook_id;
  std::string delivery;
  std::string event;
  std::string signature;
  std::string signature256;
  std::string user_agent;
  std::string installation_target_type;
  std::string installation_target_id;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Header, hook_id, delivery, event, signature,
                                   signature256, user_agent,
                                   installation_target_type,
                                   installation_target_id)
}  // namespace webhook
}  // namespace github
}  // namespace camellia
