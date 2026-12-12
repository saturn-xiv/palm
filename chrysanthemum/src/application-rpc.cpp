
#include "chrysanthemum/accounting.hpp"
#include "chrysanthemum/application.hpp"
#include "chrysanthemum/cms.hpp"
#include "chrysanthemum/curricula.hpp"
#include "chrysanthemum/forum.hpp"
#include "chrysanthemum/hydrangea.hpp"

#include <csignal>

#include <grpcpp/ext/proto_server_reflection_plugin.h>
#include <grpcpp/grpcpp.h>
#include <grpcpp/health_check_service_interface.h>

static std::atomic<bool> gl_stop_flag{false};
static void signal_handler(int) { gl_stop_flag.store(true); }

// https://grpc.io/docs/guides/server-graceful-stop/#language-support
void chrysanthemum::Application::rpc(const std::filesystem::path& config_file,
                                     uint16_t port) const {
  std::signal(SIGINT, signal_handler);
  std::signal(SIGTERM, signal_handler);

  spdlog::debug("load configuration from {}", config_file.string());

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
  std::thread reaper([&]() {
    while (!gl_stop_flag.load()) {
      std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
    spdlog::warn("shutdown...");
    server->Shutdown(std::chrono::system_clock::now() +
                     std::chrono::seconds(5));
  });

  spdlog::info("server listening on http://{}", address);
  server->Wait();
  reaper.join();
}
