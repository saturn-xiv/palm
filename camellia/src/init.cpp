#include "camellia/env.hpp"
#include "palm/version.hpp"

#include <boost/version.hpp>

#include <absl/log/initialize.h>
#include <flatbuffers/flatbuffers.h>
#include <grpcpp/grpcpp.h>
#include <hiredis/hiredis.h>
#include <libpq-fe.h>
#include <openssl/opensslv.h>
#include <rabbitmq-c/amqp.h>
#include <sodium.h>
#include <spdlog/spdlog.h>
#include <tink/config/tink_config.h>
#include <tink/jwt/jwt_mac_config.h>
#include <tink/version.h>

// #include <graphqlservice/internal/Version.h>

bool camellia::init(bool debug) {
  absl::InitializeLog();
  spdlog::set_level(debug ? spdlog::level::debug : spdlog::level::info);
  {
    spdlog::debug("run {} on debug mode {}({})", palm::PROJECT_NAME,
                  palm::GIT_VERSION, palm::BUILD_TIME);

    spdlog::debug("Boost v{}.{}.{}", (BOOST_VERSION / 100000),
                  (BOOST_VERSION / 100 % 1000), (BOOST_VERSION % 100));
    spdlog::debug("{}", OPENSSL_VERSION_TEXT);
    spdlog::debug("Tink v{}", crypto::tink::Version::kTinkVersion);
    spdlog::debug("Libsodium v{}", SODIUM_VERSION_STRING);
    {
      const auto v = PQlibVersion();
      spdlog::debug("Libpq v{}.{}.{}", v / 10000, (v / 100) % 100, v % 100);
    }
    spdlog::debug("Hiredis v{}.{}.{}", HIREDIS_MAJOR, HIREDIS_MINOR,
                  HIREDIS_PATCH);
    spdlog::debug("Librabbitmq v{}", AMQP_VERSION_STRING);
    spdlog::debug("{}", flatbuffers::flatbuffers_version_string());
    spdlog::debug(
        "Protocol Buffers v{}",
        google::protobuf::internal::VersionString(GOOGLE_PROTOBUF_VERSION));
    spdlog::debug("gRPC v{}", grpc::Version());
  }
  // spdlog::debug("GraphQL v{}", graphql::internal::FullVersion);
  if (sodium_init() < 0) {
    spdlog::error(
        "the libsodium couldn't be initialized; it is not safe to use");
    return false;
  }
  {
    const auto status = crypto::tink::TinkConfig::Register();
    if (!status.ok()) {
      spdlog::error("failed to register tink");
      return false;
    }
  }
  {
    const auto status = crypto::tink::JwtMacRegister();
    if (!status.ok()) {
      spdlog::error("failed to register tink-jwt");
      return false;
    }
  }
  return true;
}

bool camellia::permission(const std::filesystem::path& file) {
  const auto it = std::filesystem::status(file).permissions();

  return (it & std::filesystem::perms::owner_read) !=
             std::filesystem::perms::none &&
         (it & std::filesystem::perms::owner_exec) ==
             std::filesystem::perms::none &&
         (it & std::filesystem::perms::group_read) ==
             std::filesystem::perms::none &&
         (it & std::filesystem::perms::group_write) ==
             std::filesystem::perms::none &&
         (it & std::filesystem::perms::group_exec) ==
             std::filesystem::perms::none &&
         (it & std::filesystem::perms::others_read) ==
             std::filesystem::perms::none &&
         (it & std::filesystem::perms::others_write) ==
             std::filesystem::perms::none &&
         (it & std::filesystem::perms::others_exec) ==
             std::filesystem::perms::none;
}
