#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers.hpp>
#include <catch2/matchers/catch_matchers_vector.hpp>

#include "camellia/sha.hpp"

#include <print>

TEST_CASE("Hashing", "[ssha512]") {
  const std::string hi = "Hello, Palm!";
  for (auto i = 1; i < 10; i++) {
    const std::string it = camellia::ssha512::sign(hi, 8);
    std::println("SSHA512({}): doveadm pw -t '{}' -p '{}'", i, it, hi);
    REQUIRE(camellia::ssha512::verify(it, hi));
  }
}
