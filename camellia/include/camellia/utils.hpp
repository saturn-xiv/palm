#pragma once

#include <string>

namespace camellia {
bool init(bool debug);
namespace gravatar {
std::string hash(const std::string& email);
std::string image(const std::string& email);
}  // namespace gravatar
}  // namespace camellia
