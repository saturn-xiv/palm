#include "camellia/hmac.hpp"

#include <boost/algorithm/hex.hpp>

#include <openssl/evp.h>
#include <spdlog/spdlog.h>

std::optional<std::string> camellia::hmac256::compute(
    const std::string& key, const std::string& message) {
  std::vector<unsigned char> mac(EVP_MAX_MD_SIZE);
  {
    size_t len = 0;

    unsigned char* res = EVP_Q_mac(
        nullptr, "HMAC", nullptr, "SHA256", nullptr, key.data(), key.size(),
        reinterpret_cast<const unsigned char*>(message.data()), message.size(),
        mac.data(), mac.size(), &len);
    if (res == nullptr) {
      return std::nullopt;
    }

    mac.resize(len);
  }

  std::string out;
  out.reserve(mac.size() * 2);
  boost::algorithm::hex_lower(mac.begin(), mac.end(), std::back_inserter(out));
  return out;
}
