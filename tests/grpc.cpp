#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers.hpp>
#include <catch2/matchers/catch_matchers_vector.hpp>

#include "camellia/camellia.hpp"

#include <print>

namespace palm {
namespace testing {
struct Hi {};
}  // namespace testing
}  // namespace palm

TEST_CASE("gRPC", "[serial]") {
  google::protobuf::Arena arena;

  {
    const std::string code = "hi";
    auto role = palm::dahlia::role(&arena, code);
    auto buf = palm::to_string(role);
    REQUIRE(buf.has_value());
    std::println("role({}): {}", code, buf.value());
    {
      auto tmp =
          google::protobuf::Arena::Create<palm::dahlia::v1::Subject>(&arena);
      REQUIRE(palm::from_string(tmp, buf.value()));
      REQUIRE(tmp->has_role());
      REQUIRE(tmp->role().code() == code);
    }
  }
  {
    const uint64_t id = 123;
    auto role = palm::dahlia::role(&arena, id);
    auto buf = palm::to_string(role);
    REQUIRE(buf.has_value());
    std::println("role({}): {}", id, buf.value());
    {
      auto tmp =
          google::protobuf::Arena::Create<palm::dahlia::v1::Subject>(&arena);
      REQUIRE(palm::from_string(tmp, buf.value()));
      REQUIRE(tmp->has_role());
      REQUIRE(tmp->role().id() == id);
    }
  }
  {
    const std::string code = "hi";
    auto object = palm::dahlia::object<palm::testing::Hi>(&arena, code);
    auto buf = palm::to_string(object);
    REQUIRE(buf.has_value());
    std::println("object({}): {}", code, buf.value());
    {
      auto tmp =
          google::protobuf::Arena::Create<palm::dahlia::v1::Object>(&arena);
      REQUIRE(palm::from_string(tmp, buf.value()));
      REQUIRE(tmp->has_code());
      REQUIRE(!tmp->has_id());
      REQUIRE(!tmp->has_all());
    }
  }
  {
    const uint64_t id = 123;
    auto object = palm::dahlia::object<palm::testing::Hi>(&arena, id);
    auto buf = palm::to_string(object);
    REQUIRE(buf.has_value());
    std::println("object({}): {}", id, buf.value());
    {
      auto tmp =
          google::protobuf::Arena::Create<palm::dahlia::v1::Object>(&arena);
      REQUIRE(palm::from_string(tmp, buf.value()));
      REQUIRE(tmp->has_id());
      REQUIRE(!tmp->has_code());
      REQUIRE(!tmp->has_all());
    }
  }
  {
    auto object = palm::dahlia::object<palm::testing::Hi>(&arena);
    auto buf = palm::to_string(object);
    REQUIRE(buf.has_value());
    std::println("object(): {}", buf.value());
    {
      auto tmp =
          google::protobuf::Arena::Create<palm::dahlia::v1::Object>(&arena);
      REQUIRE(palm::from_string(tmp, buf.value()));
      REQUIRE(tmp->has_all());
      REQUIRE(!tmp->has_id());
      REQUIRE(!tmp->has_code());
    }
  }
}
