#pragma once

#include <chrono>
#include <cstdint>
#include <optional>
#include <set>
#include <string>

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

  inline static const std::string BEARER = "Bearer";

 private:
  static inline int64_t epoch(
      const std::chrono::time_point<std::chrono::system_clock>& tp) {
    return std::chrono::duration_cast<std::chrono::seconds>(
               tp.time_since_epoch())
        .count();
  }

  std::string _name;
  inline static const std::string PAYLOAD_KEY = "ext";
};
}  // namespace loquat
