#include "camellia/hmac.hpp"

#include <boost/algorithm/hex.hpp>

#include <openssl/evp.h>
#include <spdlog/spdlog.h>

#if defined(OPENSSL_IS_BORINGSSL)
#include <openssl/hmac.h>
#endif

std::optional<std::string> camellia::hmac256::compute(
    const std::string& key, const std::string& message) {
  std::vector<unsigned char> mac(EVP_MAX_MD_SIZE);
  {
#if defined(OPENSSL_IS_BORINGSSL)
    unsigned int len = 0;
    const EVP_MD* md = EVP_get_digestbyname("SHA256");
    if (md == NULL) {
      return std::nullopt;
    }
    unsigned char* res =
        HMAC(md, key.data(), key.size(),
             reinterpret_cast<const unsigned char*>(message.data()),
             message.size(), mac.data(), &len);
#else
    size_t len = 0;
    unsigned char* res = EVP_Q_mac(
        nullptr, "HMAC", nullptr, "SHA256", nullptr, key.data(), key.size(),
        reinterpret_cast<const unsigned char*>(message.data()), message.size(),
        mac.data(), mac.size(), &len);

#endif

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
