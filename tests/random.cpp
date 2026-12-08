#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers.hpp>
#include <catch2/matchers/catch_matchers_vector.hpp>

#include "camellia/random.hpp"

#include <print>

#include <cppcodec/base64_url_unpadded.hpp>

TEST_CASE("Datetime", "[timestamp]") {
  std::println("timestamp: {}", camellia::timestamp());
}

TEST_CASE("UUID", "[uuid-v4]") {
  for (auto i = 1; i < 10; i++) {
    std::println("uuid({}): {}", i, camellia::uuid());
  }
}

TEST_CASE("Random alphanumeric string", "[alphanumeric]") {
  const size_t len = 16;
  for (auto i = 1; i < 10; i++) {
    const auto it = camellia::random::alphanumeric(len);
    REQUIRE(16 == it.length());
    std::println("random alphanumeric({}): {}", i, it);
  }
}

TEST_CASE("Random bytes", "[bytes]") {
  const size_t len = 16;
  for (auto i = 1; i < 10; i++) {
    const auto it = camellia::random::bytes(len);
    REQUIRE(16 == it.size());
    std::println("random bytes({}): {}", i,
                 cppcodec::base64_url_unpadded::encode(it));
  }
}
