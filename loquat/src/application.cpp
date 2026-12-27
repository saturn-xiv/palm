#include "loquat/application.hpp"

#include <csignal>
#include <cstdlib>

#include <absl/log/initialize.h>
#include <grpcpp/ext/proto_server_reflection_plugin.h>
#include <grpcpp/grpcpp.h>
#include <grpcpp/health_check_service_interface.h>
#include <openssl/opensslv.h>
#include <sodium.h>
#include <spdlog/spdlog.h>
#include <tink/config/tink_config.h>
#include <tink/jwt/jwt_mac_config.h>
#include <tink/version.h>
#include <palm/version.hpp>
#include "loquat/services.hpp"

static std::atomic<bool> gl_shutdown_requested{false};
static void signal_handler(int signum) {
  spdlog::warn("receive signal {}", signum);
  gl_shutdown_requested.store(true, std::memory_order_release);
}

static bool init(bool debug) {
  absl::InitializeLog();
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

int loquat::Application::launch(int argc, char** argv) const {
  if (!init(true)) {
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}

void loquat::Application::rpc(uint16_t port) const {
  std::signal(SIGINT, signal_handler);
  std::signal(SIGTERM, signal_handler);

  const std::string address = std::format("0.0.0.0:{}", port);
  loquat::AeadService aead_service("aead");
  loquat::JwtService jwt_service("jwt");
  loquat::MacService mac_service("mac");
  loquat::Argon2idService argon2id_service;

  grpc::EnableDefaultHealthCheckService(true);
  grpc::reflection::InitProtoReflectionServerBuilderPlugin();
  grpc::ServerBuilder builder;

  builder.AddListeningPort(address, grpc::InsecureServerCredentials());
  builder.RegisterService(&aead_service);
  builder.RegisterService(&jwt_service);
  builder.RegisterService(&mac_service);
  builder.RegisterService(&argon2id_service);

  std::unique_ptr<grpc::Server> server(builder.BuildAndStart());
  if (!server) {
    spdlog::error("failed to start gRPC server");
    return;
  }
  std::jthread shutdown_watcher([&server](std::stop_token stoken) {
    while (!gl_shutdown_requested.load(std::memory_order_acquire) &&
           !stoken.stop_requested()) {
      std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    if (gl_shutdown_requested.load(std::memory_order_acquire)) {
      spdlog::warn("draining active RPCs...");
      auto deadline =
          std::chrono::system_clock::now() + std::chrono::seconds(5);
      server->Shutdown(deadline);
    }
  });

  spdlog::info("server listening on http://{}", address);
  server->Wait();
  shutdown_watcher.request_stop();
}
