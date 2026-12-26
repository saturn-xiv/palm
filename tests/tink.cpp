#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers.hpp>
#include <catch2/matchers/catch_matchers_vector.hpp>
#include <catch2/reporters/catch_reporter_event_listener.hpp>
#include <catch2/reporters/catch_reporter_registrars.hpp>

#include "camellia/random.hpp"

#include <chrono>
#include <print>
#include <set>

#include <cppcodec/base64_url_unpadded.hpp>

#define PALM_CAMELLIA_HI "Hello, Palm!"

class GlobalSetupListener : public Catch::EventListenerBase {
 public:
  using Catch::EventListenerBase::EventListenerBase;

  void testRunStarting(Catch::TestRunInfo const&) override {
    // {
    //   const auto status = crypto::tink::TinkConfig::Register();
    //   REQUIRE(status.ok());
    // }
    // {
    //   const auto status = crypto::tink::JwtMacRegister();
    //   REQUIRE(status.ok());
    // }
  }

  void testRunEnded(Catch::TestRunStats const&) override {}
};

CATCH_REGISTER_LISTENER(GlobalSetupListener)

TEST_CASE("Google tink", "[aead]") {
  // camellia::Aead aead;
  // for (auto i = 1; i < 10; i++) {
  //   std::vector<uint8_t> salt = camellia::random::bytes(16);
  //   std::string associated(salt.begin(), salt.end());
  //   const auto cipher = aead.encrypt(PALM_CAMELLIA_HI, associated);
  //   REQUIRE(cipher.has_value());
  //   {
  //     std::vector<uint8_t> buf(cipher->begin(), cipher->end());
  //     std::println("encrypt '{}'({}): {}", PALM_CAMELLIA_HI, i,
  //                  cppcodec::base64_url_unpadded::encode(buf));
  //   }
  //   {
  //     const auto tmp = aead.decrypt(cipher.value(), associated);
  //     REQUIRE(tmp.has_value());
  //     REQUIRE(tmp.value() == PALM_CAMELLIA_HI);
  //   }
  // }
}

TEST_CASE("Google tink", "[mac]") {
  // camellia::Mac mac;
  // const auto hashed = mac.compute(PALM_CAMELLIA_HI);
  // REQUIRE(hashed.has_value());
  // {
  //   std::vector<uint8_t> buf(hashed->begin(), hashed->end());
  //   std::println("hmac '{}': {}", PALM_CAMELLIA_HI,
  //                cppcodec::base64_url_unpadded::encode(buf));
  // }
  // REQUIRE(mac.verify(hashed.value(), PALM_CAMELLIA_HI));
}

TEST_CASE("Google tink", "[jwt]") {
  //   camellia::Jwt jwt;
  //   const std::string issuer = "iii";
  //   const std::string subject = "sss";
  //   const std::string audience = "a9";
  //   const std::string payload = "ppp";
  //   const std::set<std::string> audiences{"a1", "a2", "a3", audience};
  //
  //   const auto now = std::chrono::system_clock::now();
  //   const auto expired_at = now + std::chrono::weeks{1};
  //   const auto not_before = now - std::chrono::minutes{5};
  //
  //   const auto now_s = std::chrono::floor<std::chrono::seconds>(now);
  //   const auto expired_at_s =
  //       std::chrono::floor<std::chrono::seconds>(expired_at);
  //   const auto not_before_s =
  //       std::chrono::floor<std::chrono::seconds>(not_before);
  //   {
  //     const auto token = jwt.compute(
  //         std::nullopt, std::nullopt, issuer, subject, audiences,
  //         absl::FromUnixSeconds(now_s.time_since_epoch().count()),
  //         absl::FromUnixSeconds(not_before_s.time_since_epoch().count()),
  //         absl::FromUnixSeconds(expired_at_s.time_since_epoch().count()),
  //         std::nullopt);
  //     REQUIRE(token.has_value());
  //     std::println("jwt token without payload: {}", token.value());
  //     {
  //       const auto reply = jwt.verify(token.value(), issuer, audience);
  //       REQUIRE(reply.has_value());
  //       REQUIRE(reply->first == subject);
  //       REQUIRE_FALSE(reply->second.has_value());
  //     }
  //   }
  //
  //   {
  //     const auto token = jwt.compute(
  //         std::nullopt, std::nullopt, issuer, subject, audiences,
  //         absl::FromUnixSeconds(now_s.time_since_epoch().count()),
  //         absl::FromUnixSeconds(not_before_s.time_since_epoch().count()),
  //         absl::FromUnixSeconds(expired_at_s.time_since_epoch().count()),
  //         {payload});
  //     REQUIRE(token.has_value());
  //     std::println("jwt token with payload: {}", token.value());
  //     {
  //       const auto reply = jwt.verify(token.value(), issuer, audience);
  //       REQUIRE(reply.has_value());
  //       REQUIRE(reply->first == subject);
  //       REQUIRE(reply->second.has_value());
  //       REQUIRE(reply->second.value() == payload);
  //     }
  //   }
}

TEST_CASE("Libsodium", "[argon2id]") {
  for (auto i = 1; i < 10; i++) {
    // const auto it = camellia::argon2id::compute(PALM_CAMELLIA_HI);
    // REQUIRE(it.has_value());
    // std::println("argon2id '{}'({}): {}", PALM_CAMELLIA_HI, i, it.value());
    // REQUIRE(camellia::argon2id::verify(it.value(), PALM_CAMELLIA_HI));
  }
}
