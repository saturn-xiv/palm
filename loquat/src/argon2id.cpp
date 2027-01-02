#include "loquat/argon2.hpp"

#include <algorithm>
#include <climits>
#include <cstdint>
#include <random>
#include <vector>

#include <argon2.h>
#include <spdlog/spdlog.h>

static inline std::vector<uint8_t> generate_salt(size_t len) {
  std::vector<uint8_t> buf(len);
  thread_local std::random_device rd;
  thread_local std::independent_bits_engine<std::mt19937, CHAR_BIT, uint8_t>
      gen(rd());
  std::generate(buf.begin(), buf.end(), std::ref(gen));

  return buf;
}

std::optional<std::string> loquat::argon2id::compute(
    const std::string& password) {
  // OWASP recommended minimum parameters for Argon2id
  const uint32_t t_cost = 2;       // Iterations (time cost)
  const uint32_t m_cost = 19456;   // Memory usage in KiB (19 MiB)
  const uint32_t parallelism = 1;  // Number of threads
  const size_t hash_len = 32;      // Output hash length in bytes
  const size_t salt_len = 16;      // Salt length in bytes

  std::vector<uint8_t> salt = generate_salt(salt_len);

  size_t encoded_len = argon2_encodedlen(t_cost, m_cost, parallelism, salt_len,
                                         hash_len, Argon2_id);
  std::vector<char> encoded(encoded_len);

  int status = argon2id_hash_encoded(
      t_cost, m_cost, parallelism, password.data(), password.size(),
      salt.data(), salt.size(), hash_len, encoded.data(), encoded.size());

  if (status != ARGON2_OK) {
    spdlog::error(std::string("Argon2 hashing failed: {}"),
                  argon2_error_message(status));
    return std::nullopt;
  }

  const std::string it(encoded.begin(), encoded.end());
  return it;
}

bool loquat::argon2id::verify(const std::string& hashed,
                              const std::string& password) {
  const int status =
      argon2id_verify(hashed.c_str(), password.data(), password.size());
  if (status == ARGON2_OK) {
    return true;
  }
  if (status != ARGON2_VERIFY_MISMATCH) {
    spdlog::error("argon2id verification error: {}",
                  argon2_error_message(status));
  }

  return false;
}
