#pragma once

#include <httplib.h>
#include <nlohmann/json.hpp>

namespace camellia {
// https://gogs.io/advancing/webhooks
namespace gogs {
namespace webhook {
struct Header {
  Header(const httplib::Request& request);
  bool verify(const std::string& key, const std::string& body) const;

  std::string delivery;
  std::string event;
  std::string signature;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Header, delivery, event, signature)
}  // namespace webhook
}  // namespace gogs
}  // namespace camellia
