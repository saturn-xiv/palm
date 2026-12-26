#include "loquat/jwt.hpp"
#include "./keyset.hpp"

#include <memory>
#include <mutex>

#include <spdlog/spdlog.h>
#include <tink/jwt/internal/jwt_mac_impl.h>
#include <tink/jwt/internal/jwt_mac_internal.h>
#include <tink/jwt/jwt_key_templates.h>
#include <tink/jwt/jwt_signature_config.h>
#include <tink/jwt/jwt_validator.h>
#include <tink/jwt/raw_jwt.h>

static std::mutex gl_locker;

static std::unique_ptr<crypto::tink::JwtMac> load_keyset(
    const std::string& name) {
  const std::lock_guard<std::mutex> lock(gl_locker);

  loquat::Keyset keyset(name);
  auto handle = keyset.load(crypto::tink::JwtHs512Template());

  auto jwt_r = handle->GetPrimitive<crypto::tink::JwtMac>(
      crypto::tink::ConfigGlobalRegistry());
  {
    const auto status = jwt_r.status();
    if (!status.ok()) {
      spdlog::error("{}", status.message());
      return nullptr;
    }
  }
  auto jwt = std::move(jwt_r.value());
  return jwt;
}

std::optional<std::pair<std::string, std::optional<std::string>>>
loquat::Jwt::verify(const std::string& token, const std::string& issuer,
                    const std::string& audience) const {
  spdlog::debug("verify issuer({}) audience({}) token({})", issuer, audience,
                token);
  auto validator_b = crypto::tink::JwtValidatorBuilder()
                         .IgnoreTypeHeader()
                         .ExpectIssuer(issuer)
                         .ExpectAudience(audience)
                         .ExpectIssuedInThePast();

  auto validator_r = validator_b.Build();
  {
    const auto status = validator_r.status();
    if (!status.ok()) {
      spdlog::error("{}", status.message());
      return std::nullopt;
    }
  }
  auto validator = std::move(validator_r.value());

  auto jwt = load_keyset(this->_name);
  auto payload_r = jwt->VerifyMacAndDecode(token, validator);
  {
    const auto status = payload_r.status();
    if (!status.ok()) {
      spdlog::error("{}", status.message());
      return std::nullopt;
    }
  }
  auto payload = std::move(payload_r.value());

  // https://github.com/tink-crypto/tink-cc/blob/main/tink/jwt/verified_jwt.h#L53
  auto subject_r = payload.GetSubject();
  {
    const auto status = subject_r.status();
    if (!status.ok()) {
      spdlog::error("{}", status.message());
      return std::nullopt;
    }
  }
  auto subject = std::move(subject_r.value());

  std::optional<std::string> jwt_id = std::nullopt;
  if (payload.HasJwtId()) {
    auto ir = payload.GetJwtId();
    {
      const auto status = ir.status();
      if (!status.ok()) {
        spdlog::error("{}", status.message());
        return std::nullopt;
      }
    }
    auto iv = std::move(ir.value());
    jwt_id = std::optional<std::string>{iv};
  }

  std::optional<std::string> payload_ = std::nullopt;
  if (payload.HasStringClaim(loquat::Jwt::PAYLOAD_KEY)) {
    auto ir = payload.GetStringClaim(loquat::Jwt::PAYLOAD_KEY);
    {
      const auto status = ir.status();
      if (!status.ok()) {
        spdlog::error("{}", status.message());
        return std::nullopt;
      }
    }
    auto iv = std::move(ir.value());
    payload_ = std::optional<std::string>{iv};
  }

  spdlog::debug("get jwt-id({}) subject({})", jwt_id.value_or(""), subject);
  return std::make_pair(subject, payload_);
}

inline absl::Time to_time(
    const std::chrono::time_point<std::chrono::system_clock>& tp) {
  const auto it =
      std::chrono::duration_cast<std::chrono::seconds>(tp.time_since_epoch())
          .count();
  return absl::FromUnixSeconds(it);
}

std::optional<std::string> loquat::Jwt::compute(
    const std::optional<std::string> jwt_id,
    const std::optional<std::string> key_id, const std::string& issuer,
    const std::string& subject, const std::set<std::string> audiences,
    const std::chrono::time_point<std::chrono::system_clock>& issued_at,
    const std::chrono::time_point<std::chrono::system_clock>& not_before,
    const std::chrono::time_point<std::chrono::system_clock>& expired_at,
    const std::optional<std::string> payload) const {
  spdlog::debug(
      "sign token for jwt-id({}) key-id({}) issuer({}) subject({}) "
      "audiences({})",
      jwt_id.value_or(""), key_id.value_or(""), issuer, subject,
      absl::StrJoin(audiences, ","));
  // https://github.com/tink-crypto/tink-cc/blob/main/tink/jwt/raw_jwt.h#L101
  auto raw_rb = crypto::tink::RawJwtBuilder()
                    .SetIssuer(issuer)
                    .SetSubject(subject)
                    .SetNotBefore(to_time(not_before))
                    .SetIssuedAt(to_time(issued_at))
                    .SetExpiration(to_time(expired_at));
  if (jwt_id) {
    raw_rb = raw_rb.SetJwtId(jwt_id.value());
  }
  for (const auto& it : audiences) {
    raw_rb = raw_rb.AddAudience(it);
  }
  if (payload) {
    raw_rb = raw_rb.AddStringClaim(loquat::Jwt::PAYLOAD_KEY, payload.value());
  }

  auto raw_r = raw_rb.Build();
  {
    const auto status = raw_r.status();
    if (!status.ok()) {
      spdlog::error("{}", status.message());
      return std::nullopt;
    }
  }
  auto raw = std::move(raw_r.value());

  auto jwt = load_keyset(this->_name);
  auto token_r = jwt->ComputeMacAndEncode(raw);
  {
    const auto status = token_r.status();
    if (!status.ok()) {
      spdlog::error("{}", status.message());
      return std::nullopt;
    }
  }
  auto token = std::move(token_r.value());
  return token;
}
