#pragma once

#include <chrono>
#include <cstdint>
#include <optional>
#include <set>
#include <string>

#include <boost/algorithm/string.hpp>

#include <grpcpp/grpcpp.h>
#include <httplib.h>

namespace loquat {
// https://github.com/google/tink/blob/master/docs/JWT-HOWTO.md
// https://www.jwt.io/
class Jwt {
 public:
  Jwt(const std::string& name) : _name(name) {}

  std::optional<std::pair<std::string, std::optional<std::string>>> verify(
      const std::string& token, const std::string& issuer,
      const std::string& audience) const;

  std::optional<std::string> compute(
      const std::optional<std::string> jwt_id,
      const std::optional<std::string> key_id, const std::string& issuer,
      const std::string& subject, const std::set<std::string> audiences,
      int64_t issued_at, int64_t not_before, int64_t expired_at,
      const std::optional<std::string> payload) const;
  inline std::optional<std::string> compute(
      const std::optional<std::string> jwt_id,
      const std::optional<std::string> key_id, const std::string& issuer,
      const std::string& subject, const std::set<std::string> audiences,
      const std::chrono::time_point<std::chrono::system_clock>& issued_at,
      const std::chrono::time_point<std::chrono::system_clock>& not_before,
      const std::chrono::time_point<std::chrono::system_clock>& expired_at,
      const std::optional<std::string> payload) const {
    return this->compute(jwt_id, key_id, issuer, subject, audiences,
                         Jwt::epoch(issued_at), Jwt::epoch(not_before),
                         Jwt::epoch(expired_at), payload);
  }
  static inline std::optional<std::string> token(const std::string& auth) {
    if (boost::algorithm::starts_with(auth, BEARER)) {
      const std::string it =
          boost::algorithm::erase_head_copy(auth, BEARER.size());
      return {it};
    }
    return std::nullopt;
  }
  static inline std::optional<std::string> token(
      const httplib::Request& request) {
    return Jwt::token(request.get_header_value(AUTHORIZATION));
  };
  static inline std::optional<std::string> token(grpc::ServerContext* context) {
    const auto metadata = context->client_metadata();
    auto it = metadata.find(boost::algorithm::to_lower_copy(AUTHORIZATION));
    if (it != metadata.end()) {
      std::string auth(it->second.begin(), it->second.end());
      return Jwt::token(auth);
    }
    return std::nullopt;
  }
  static inline int64_t epoch(
      const std::chrono::time_point<std::chrono::system_clock>& tp) {
    return std::chrono::duration_cast<std::chrono::seconds>(
               tp.time_since_epoch())
        .count();
  }

  inline static const std::string BEARER = "Bearer ";
  inline static const std::string AUTHORIZATION = "Authorization";

 private:
  std::string _name;
  inline static const std::string PAYLOAD_KEY = "ext";
};
}  // namespace loquat
