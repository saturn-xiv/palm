#include "loquat/application.hpp"

#include <cstdlib>

#include <absl/log/initialize.h>
#include <grpcpp/grpcpp.h>
#include <openssl/opensslv.h>
#include <sodium.h>
#include <spdlog/spdlog.h>
#include <tink/config/tink_config.h>
#include <tink/jwt/jwt_mac_config.h>
#include <tink/version.h>

int loquat::Application::launch(int argc, char** argv) const {
  absl::InitializeLog();
  bool debug = true;
  spdlog::set_level(debug ? spdlog::level::debug : spdlog::level::info);
  {
    spdlog::debug("{}", OPENSSL_VERSION_TEXT);
    spdlog::debug("Tink v{}", crypto::tink::Version::kTinkVersion);
    spdlog::debug("Libsodium v{}", SODIUM_VERSION_STRING);
    spdlog::debug(
        "Protocol Buffers v{}",
        google::protobuf::internal::VersionString(GOOGLE_PROTOBUF_VERSION));
    spdlog::debug("gRPC v{}", grpc::Version());
  }
  if (sodium_init() < 0) {
    spdlog::error(
        "the libsodium couldn't be initialized; it is not safe to use");
    return EXIT_FAILURE;
  }
  {
    const auto status = crypto::tink::TinkConfig::Register();
    if (!status.ok()) {
      spdlog::error("failed to register tink");
      return EXIT_FAILURE;
    }
  }
  {
    const auto status = crypto::tink::JwtMacRegister();
    if (!status.ok()) {
      spdlog::error("failed to register tink-jwt");
      return EXIT_FAILURE;
    }
  }
  return EXIT_SUCCESS;
}
