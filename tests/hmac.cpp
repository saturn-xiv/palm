#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers.hpp>
#include <catch2/matchers/catch_matchers_vector.hpp>

#include "camellia/hmac.hpp"

#define CAMELLIA_KEY "quiebeeho5xekuivoh4piengoZaiB6Mu"
#define CAMELLIA_HI "Hello, World!"
TEST_CASE("HMac", "[hmac256]") {
  REQUIRE(camellia::hmac256::compute(CAMELLIA_KEY, CAMELLIA_HI) ==
          "c28eec1ee62e00465271290371952b548b5cab61fec1ceb5dafc1dd912e1fca3");
}
