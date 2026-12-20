#pragma once

#include <chrono>
#include <optional>
#include <set>
#include <string>

namespace loquat {
// https://github.com/google/tink/blob/master/docs/JWT-HOWTO.md
// https://www.jwt.io/
class Jwt {
 public:
  Jwt() {}

  std::optional<std::pair<std::string, std::optional<std::string>>> verify(
      const std::string& token, const std::string& issuer,
      const std::string& audience) const;
  std::optional<std::string> compute(
      const std::optional<std::string> jwt_id,
      const std::optional<std::string> key_id, const std::string& issuer,
      const std::string& subject, const std::set<std::string> audiences,
      const std::chrono::system_clock::time_point& issued_at,
      const std::chrono::system_clock::time_point& not_before,
      const std::chrono::system_clock::time_point& expired_at,
      const std::optional<std::string> payload) const;

  inline static const std::string BEARER = "Bearer";

 private:
  inline static const std::string PAYLOAD_KEY = "ext";
};

class Mac {
 public:
  Mac() {}
  std::optional<std::string> compute(const std::string& plain) const;
  bool verify(const std::string& code, const std::string& plain) const;

 private:
};

class Aead {
 public:
  Aead() {}
  std::optional<std::string> encrypt(const std::string& plain,
                                     const std::string& associated_data) const;
  std::optional<std::string> decrypt(const std::string& cipher,
                                     const std::string& associated_data) const;

 private:
};

namespace argon2id {
std::optional<std::string> compute(const std::string& password);
bool verify(const std::string& hashed, const std::string& password);
}  // namespace argon2id
}  // namespace loquat
