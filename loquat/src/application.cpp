#include "loquat/application.hpp"
#include "loquat/services.hpp"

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
#include <argparse/argparse.hpp>
#include <palm/version.hpp>

static std::atomic<bool> gl_shutdown_requested{false};

static void signal_handler(int signum) {
  spdlog::warn("receive signal {}", signum);
  gl_shutdown_requested.store(true, std::memory_order_relaxed);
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
  const std::string version = palm::version();

  const std::string VERSION_LONG = "--version";
  const std::string DEBUG_LONG = "--debug";
  const std::string PORT_LONG = "--port";

  argparse::ArgumentParser program(palm::PROJECT_NAME, version,
                                   argparse::default_arguments::help);

  program.add_description("A collection of cryptographic services.");
  program.add_epilog(palm::PROJECT_HOME);

  program.add_argument("-v", VERSION_LONG).help("show version").flag();
  program.add_argument("-d", DEBUG_LONG).help("run on debug mode").flag();
  program.add_argument("-p", PORT_LONG)
      .help("port to listen")
      .default_value(8080)
      .scan<'i', int>()
      .required();

  program.parse_args(argc, argv);
  if (program.get<bool>(VERSION_LONG) == true) {
    std::cout << version << std::endl;
    return EXIT_SUCCESS;
  }

  if (!init(program.get<bool>(DEBUG_LONG))) {
    return EXIT_FAILURE;
  }
  const int port = program.get<int>(PORT_LONG);
  return this->rpc(static_cast<uint16_t>(port));
}

int loquat::Application::rpc(uint16_t port) const {
  const std::string address = fmt::format("0.0.0.0:{}", port);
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
    return EXIT_FAILURE;
  }
  spdlog::info("server({}) listening on http://{}", palm::version(), address);
  std::signal(SIGINT, signal_handler);
  std::signal(SIGTERM, signal_handler);

  std::thread shutdown_watcher([&server]() {
    while (!gl_shutdown_requested.load(std::memory_order_relaxed)) {
      std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    spdlog::warn("draining active RPCs...");
    auto deadline = std::chrono::system_clock::now() + std::chrono::seconds(5);
    server->Shutdown(deadline);
  });

  server->Wait();
  if (shutdown_watcher.joinable()) {
    shutdown_watcher.join();
  }
  spdlog::info("server gracefully shut down.");
  return EXIT_SUCCESS;
}
