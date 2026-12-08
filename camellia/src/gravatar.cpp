#include "camellia/sha.hpp"
#include "camellia/utils.hpp"

#include <boost/algorithm/string.hpp>

// https://docs.gravatar.com/rest/hash/
std::string camellia::gravatar::hash(const std::string& email) {
  std::string it = boost::algorithm::trim_copy(email);
  boost::algorithm::to_lower(it);
  return camellia::sha256::sign(it);
}
// https://docs.gravatar.com/sdk/images/
std::string camellia::gravatar::image(const std::string& email) {
  const std::string it = std::format("https://gravatar.com/avatar/{}",
                                     camellia::gravatar::hash(email));
  return it;
}
