#include "loquat/env.hpp"

std::optional<std::pair<std::string, std::optional<std::string>>>
loquat::Jwt::verify(const std::string& token, const std::string& issuer,
                    const std::string& audience) const {
  // TODO
}
std::optional<std::string> loquat::Jwt::compute(
    const std::optional<std::string> jwt_id,
    const std::optional<std::string> key_id, const std::string& issuer,
    const std::string& subject, const std::set<std::string> audiences,
    const std::chrono::system_clock::time_point& issued_at,
    const std::chrono::system_clock::time_point& not_before,
    const std::chrono::system_clock::time_point& expired_at,
    const std::optional<std::string> payload) const {
  // TODO
}
