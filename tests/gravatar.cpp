#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers.hpp>
#include <catch2/matchers/catch_matchers_vector.hpp>

#include "camellia/camellia.hpp"

#include <print>

TEST_CASE("gravatar", "[hash]") {
  std::vector<std::string> items{
      "myemailaddress@example.com", "MyEmailAddress@example.com ",
      " MyEmailAddress@example.com", " MyEmailAddress@example.com "};
  for (const auto& it : items) {
    const auto tmp = camellia::gravatar::hash(it);
    std::println("gravatar hash({}): {}", it, tmp);
    REQUIRE(tmp ==
            "84059b07d4be67b806386c0aad8070a23f18836bbaae342275dc0a83414c32ee");
  }
}
