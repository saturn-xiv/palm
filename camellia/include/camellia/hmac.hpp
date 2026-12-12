#pragma once

#include <optional>
#include <string>

namespace camellia {
namespace hmac256 {
std::optional<std::string> compute(const std::string& key,
                                   const std::string& message);
}

}  // namespace camellia
