#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace camellia {
std::string timestamp();
std::string uuid();
namespace random {
std::vector<uint8_t> bytes(std::size_t len);
std::string alphanumeric(std::size_t len);
}  // namespace random
}  // namespace camellia
