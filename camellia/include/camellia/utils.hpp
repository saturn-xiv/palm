#pragma once

#include <string>

namespace camellia {
bool init(bool debug);
namespace gravatar {
// https://docs.gravatar.com/rest/hash/
std::string hash(const std::string& email);
// https://docs.gravatar.com/sdk/images/
std::string image(const std::string& email);
}  // namespace gravatar
}  // namespace camellia
