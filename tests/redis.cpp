#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers.hpp>
#include <catch2/matchers/catch_matchers_vector.hpp>

#include "camellia/cache.hpp"

template <typename T>
void __test_cache(T client) {
  const std::string key = "hello";
  const std::string value = "Hi, Palm!";
  const auto ttl = std::chrono::days(1);

  client->set(key, value,
              std::chrono::duration_cast<std::chrono::seconds>(ttl));

  const auto tmp = client->get(key);
  REQUIRE(tmp.has_value());
  REQUIRE(tmp.value() == value);
}

TEST_CASE("Redis Standalone", "[standalone]") {
  auto client =
      camellia::redis::standalone("127.0.0.1", 6379, 0, 32, {"testing"});
  __test_cache(client);
}

TEST_CASE("Redis Cluster", "[cluster]") {
  auto client = camellia::redis::cluster("127.0.0.1", 6371, 32, {"testing"});
  __test_cache(client);
}
