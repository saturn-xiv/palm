#include "camellia/sha.hpp"
#include "camellia/random.hpp"

#include <format>

#include <boost/algorithm/string.hpp>
#include <boost/hash2/sha2.hpp>

#include <openssl/sha.h>
#include <cppcodec/base64_rfc4648.hpp>

// https://mad9scientist.com/dovecot-password-creation-php/
// https://doc.dovecot.org/2.3/configuration_manual/howto/convert_password_schemes/
static std::string ssha512_sign(const std::string& password,
                                const std::vector<uint8_t>& salt) {
  std::vector<uint8_t> buf;
  buf.insert(buf.end(), password.begin(), password.end());
  buf.insert(buf.end(), salt.begin(), salt.end());

  boost::hash2::sha2_512 hasher;
  hasher.update(buf.data(), buf.size());
  auto digest = hasher.result();
  std::vector<uint8_t> tmp(digest.begin(), digest.end());
  tmp.insert(tmp.end(), salt.begin(), salt.end());

  const std::string it = std::format("{}{}", camellia::ssha512::PREFIX,
                                     cppcodec::base64_rfc4648::encode(tmp));
  return it;
}
std::string camellia::ssha512::sign(const std::string& password,
                                    size_t salt_len) {
  const auto salt = camellia::random::bytes(salt_len);
  return ssha512_sign(password, salt);
}

bool camellia::ssha512::verify(const std::string& hashed,
                               const std::string& password) {
  if (!hashed.starts_with(camellia::ssha512::PREFIX)) {
    return false;
  }
  const std::string tmp = boost::algorithm::erase_head_copy(
      hashed, camellia::ssha512::PREFIX.size());
  const std::vector<uint8_t> buf = cppcodec::base64_rfc4648::decode(tmp);
  if (buf.size() <= SHA512_DIGEST_LENGTH) {
    return false;
  }
  std::vector<uint8_t> salt(buf.begin() + SHA512_DIGEST_LENGTH, buf.end());
  return ssha512_sign(password, salt) == hashed;
}

std::string camellia::sha256::sign(const std::string& str) {
  boost::hash2::sha2_256 hasher;
  hasher.update(str.data(), str.size());
  return boost::hash2::to_string(hasher.result());
}
std::string camellia::sha256::sign(const std::vector<uint8_t>& buf) {
  boost::hash2::sha2_256 hasher;
  hasher.update(buf.data(), buf.size());
  return boost::hash2::to_string(hasher.result());
}
std::string camellia::sha512::sign(const std::string& str) {
  boost::hash2::sha2_512 hasher;
  hasher.update(str.data(), str.size());
  return boost::hash2::to_string(hasher.result());
}
std::string camellia::sha512::sign(const std::vector<uint8_t>& buf) {
  boost::hash2::sha2_512 hasher;
  hasher.update(buf.data(), buf.size());
  return boost::hash2::to_string(hasher.result());
}
