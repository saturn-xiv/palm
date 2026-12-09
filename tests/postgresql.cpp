#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers.hpp>
#include <catch2/matchers/catch_matchers_vector.hpp>

#include "camellia/db.hpp"

#include <print>

static std::shared_ptr<camellia::postgresql::Pool> open_postgresql() {
  return camellia::postgresql::open("127.0.0.1", 5432, "www", "change-me",
                                    "palm_testing", 32);
}

TEST_CASE("PostgreSql", "[types]") {
  auto pool = open_postgresql();
  {
    auto cx = pool->acquire();
    pqxx::work tx(cx.get());
    auto [timestamp, version] = tx.query1<std::string, std::string>(
        "SELECT CURRENT_TIMESTAMP, VERSION()");
    tx.commit();
    REQUIRE(version.length() > 0);
    REQUIRE(timestamp.length() > 0);
    std::println("version: {}", version);
    std::println("timestamp: {}", timestamp);
  }
}
