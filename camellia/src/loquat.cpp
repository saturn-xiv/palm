#include "camellia/loquat.hpp"

#include <loquat.pb.h>
#include <spdlog/spdlog.h>
#include <loquat/jwt.hpp>

std::optional<std::pair<std::string, std::optional<std::string>>>
camellia::loquat::Jwt::verify(const std::string& token,
                              const std::string& issuer,
                              const std::string& audience) {
  palm::loquat::v1::JwtVerifyRequest req;
  req.set_token(token);
  req.set_issuer(issuer);
  req.set_audience(audience);

  grpc::ClientContext ctx;
  palm::loquat::v1::JwtVerifyResponse res;
  auto status = this->_stub->Verify(&ctx, req, &res);
  if (!status.ok()) {
    spdlog::error("{} {}", static_cast<int>(status.error_code()),
                  status.error_message());
    return std::nullopt;
  }

  std::optional<std::string> payload =
      res.has_payload() ? std::make_optional(res.payload()) : std::nullopt;
  return std::make_pair(res.subject(), std::move(payload));
}

std::optional<std::string> camellia::loquat::Jwt::compute(
    const std::string& issuer, const std::string& subject,
    const std::set<std::string> audiences,
    const std::optional<std::string> payload, const std::chrono::seconds& ttl) {
  const auto now = std::chrono::system_clock::now();

  palm::loquat::v1::JwtComputeRequest req;
  req.set_issuer(issuer);
  req.set_subject(subject);
  req.mutable_audiences()->Add(audiences.begin(), audiences.end());
  req.mutable_issued_at()->set_seconds(::loquat::Jwt::epoch(now));
  req.mutable_not_before()->set_seconds(
      ::loquat::Jwt::epoch(now - std::chrono::seconds(1)));
  req.mutable_expired_at()->set_seconds(::loquat::Jwt::epoch(now + ttl));

  if (payload) {
    req.set_payload(payload.value());
  }
  grpc::ClientContext ctx;
  palm::loquat::v1::JwtComputeResponse res;
  auto status = this->_stub->Compute(&ctx, req, &res);
  if (!status.ok()) {
    spdlog::error("{} {}", static_cast<int>(status.error_code()),
                  status.error_message());
    return std::nullopt;
  }
  return res.token();
}
