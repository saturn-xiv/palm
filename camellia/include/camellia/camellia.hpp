#pragma once

#include "camellia/cache.hpp"
#include "camellia/db.hpp"
#include "camellia/fs.hpp"
#include "camellia/github.hpp"
#include "camellia/gogs.hpp"
#include "camellia/http.hpp"
#include "camellia/i18n.hpp"
#include "camellia/iso4217.hpp"
#include "camellia/keyset.hpp"
#include "camellia/queue.hpp"
#include "camellia/random.hpp"
#include "camellia/sha.hpp"

namespace bougainvillea {}
namespace camellia {
bool init(bool debug);
namespace gravatar {
// https://docs.gravatar.com/rest/hash/
std::string hash(const std::string& email);
// https://docs.gravatar.com/sdk/images/
std::string image(const std::string& email);
}  // namespace gravatar
}  // namespace camellia
