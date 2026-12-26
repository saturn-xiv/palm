#pragma once

#include <optional>
#include <string>

namespace loquat {
namespace argon2id {
std::optional<std::string> compute(const std::string& password);
bool verify(const std::string& hashed, const std::string& password);
}  // namespace argon2id
}  // namespace loquat
