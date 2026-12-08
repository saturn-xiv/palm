#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace camellia {
namespace ssha512 {
std::string sign(const std::string& password, size_t salt_len);
bool verify(const std::string& hashed, const std::string& password);
inline static const std::string PREFIX = "{SSHA512}";
}  // namespace ssha512

namespace sha256 {
std::string sign(const std::string& str);
std::string sign(const std::vector<uint8_t>& buf);
}  // namespace sha256
namespace sha512 {
std::string sign(const std::string& str);
std::string sign(const std::vector<uint8_t>& buf);
}  // namespace sha512
}  // namespace camellia
