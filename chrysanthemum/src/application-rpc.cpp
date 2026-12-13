
#include "chrysanthemum/accounting.hpp"
#include "chrysanthemum/application.hpp"
#include "chrysanthemum/cms.hpp"
#include "chrysanthemum/curricula.hpp"
#include "chrysanthemum/forum.hpp"
#include "chrysanthemum/hydrangea.hpp"

#include <grpcpp/ext/proto_server_reflection_plugin.h>
#include <grpcpp/health_check_service_interface.h>

static std::atomic<bool> gl_shutdown_requested{false};
static void signal_handler(int signum) {
  spdlog::warn("receive signal {}", signum);
  gl_shutdown_requested.store(true, std::memory_order_release);
}

// https://grpc.io/docs/guides/server-graceful-stop/#language-support
void chrysanthemum::Application::rpc(const toml::table& config,
                                     uint16_t port) const {
  std::signal(SIGINT, signal_handler);
  std::signal(SIGTERM, signal_handler);

  const std::string address = std::format("0.0.0.0:{}", port);
  chrysanthemum::portal::SiteService portal_site_service;
  chrysanthemum::hydrangea::StashService hydrangea_stash_service;
  chrysanthemum::hydrangea::JobService hydrangea_job_service;

  grpc::EnableDefaultHealthCheckService(true);
  grpc::reflection::InitProtoReflectionServerBuilderPlugin();
  grpc::ServerBuilder builder;

  builder.AddListeningPort(address, grpc::InsecureServerCredentials());
  builder.RegisterService(&portal_site_service);
  builder.RegisterService(&hydrangea_stash_service);
  builder.RegisterService(&hydrangea_job_service);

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
