#include "camellia/gogs.hpp"
#include "camellia/hmac.hpp"

#include <spdlog/spdlog.h>

camellia::gogs::webhook::Header::Header(const httplib::Request& req)
    : delivery(req.get_header_value("X-Gogs-Delivery")),
      event(req.get_header_value("X-Gogs-Event")),
      signature(req.get_header_value("X-Gogs-Signature")) {}

bool camellia::gogs::webhook::Header::verify(const std::string& key,
                                             const std::string& body) const {
  return camellia::hmac256::compute(key, body).value() == this->signature;
}
