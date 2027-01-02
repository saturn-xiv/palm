#include "chrysanthemum/application.hpp"
#include "chrysanthemum/hydrangea.hpp"
#include "chrysanthemum/portal.hpp"

#include <grpcpp/ext/proto_server_reflection_plugin.h>
#include <grpcpp/health_check_service_interface.h>
#include <cstdlib>

static std::atomic<bool> gl_shutdown_requested{false};
static void signal_handler(int signum) {
  spdlog::warn("receive signal {}", signum);
  gl_shutdown_requested.store(true, std::memory_order_release);
}

// https://grpc.io/docs/guides/server-graceful-stop/#language-support
int chrysanthemum::Application::rpc(const toml::table& config,
                                    uint16_t port) const {
  auto db = this->open_postgresql(config);
  if (!db) {
    spdlog::error("{}", db.error());
    return EXIT_FAILURE;
  }

  auto rabbitmq = config[RABBITMQ].as_table();
  if (rabbitmq == nullptr) {
    spdlog::error("couldn't found {} field", RABBITMQ);
    return EXIT_FAILURE;
  }
  {
    const auto res = this->init_rabbitmq(*rabbitmq);
    if (!res) {
      spdlog::error("{}", res.error());
      return EXIT_FAILURE;
    }
  }

  const std::string address = std::format("0.0.0.0:{}", port);
  chrysanthemum::portal::SiteService portal_site_service;
  chrysanthemum::portal::UserService portal_user_service;
  chrysanthemum::portal::UserByEmailService portal_user_by_email_service;
  chrysanthemum::portal::UserBySmsService portal_user_by_sms_service;
  chrysanthemum::portal::UserByGoogleOauth2Service
      portal_user_by_google_oauth2_service;
  chrysanthemum::portal::UserByWechatOauth2Service
      portal_user_by_wechat_oauth2_service;
  chrysanthemum::portal::UserByWechatMiniProgramService
      portal_user_by_wechat_mini_program_service;
  chrysanthemum::portal::LocaleService portal_locale_service;
  chrysanthemum::portal::AttachmentService portal_attachment_service;
  chrysanthemum::portal::TagService portal_tag_service;
  chrysanthemum::portal::CategoryService portal_category_service;
  chrysanthemum::portal::ShortLinkService portal_short_link_service;
  chrysanthemum::portal::VoteService portal_vote_service;
  chrysanthemum::portal::CommentService portal_comment_service;
  chrysanthemum::hydrangea::StashService hydrangea_stash_service;
  chrysanthemum::hydrangea::JobService hydrangea_job_service(db.value());

  grpc::EnableDefaultHealthCheckService(true);
  grpc::reflection::InitProtoReflectionServerBuilderPlugin();
  grpc::ServerBuilder builder;

  builder.AddListeningPort(address, grpc::InsecureServerCredentials());
  builder.RegisterService(&portal_site_service);
  builder.RegisterService(&portal_user_service);
  builder.RegisterService(&portal_user_by_email_service);
  builder.RegisterService(&portal_user_by_sms_service);
  builder.RegisterService(&portal_user_by_google_oauth2_service);
  builder.RegisterService(&portal_user_by_wechat_oauth2_service);
  builder.RegisterService(&portal_user_by_wechat_mini_program_service);
  builder.RegisterService(&portal_locale_service);
  builder.RegisterService(&portal_attachment_service);
  builder.RegisterService(&portal_tag_service);
  builder.RegisterService(&portal_category_service);
  builder.RegisterService(&portal_short_link_service);
  builder.RegisterService(&portal_vote_service);
  builder.RegisterService(&portal_comment_service);
  builder.RegisterService(&hydrangea_stash_service);
  builder.RegisterService(&hydrangea_job_service);

  std::unique_ptr<grpc::Server> server(builder.BuildAndStart());
  if (!server) {
    spdlog::error("failed to start gRPC server");
    return EXIT_FAILURE;
  }

  spdlog::info("server listening on http://{}", address);
  std::signal(SIGINT, signal_handler);
  std::signal(SIGTERM, signal_handler);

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

  server->Wait();
  shutdown_watcher.request_stop();
  spdlog::info("server gracefully shut down.");

  return EXIT_SUCCESS;
}
