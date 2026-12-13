#include "chrysanthemum/accounting.hpp"
#include "chrysanthemum/application.hpp"
#include "chrysanthemum/cms.hpp"
#include "chrysanthemum/curricula.hpp"
#include "chrysanthemum/forum.hpp"
#include "chrysanthemum/graphql.hpp"
#include "chrysanthemum/hydrangea.hpp"
#include "palm/version.hpp"

#include <boost/exception/diagnostic_information.hpp>

#include <graphqlservice/GraphQLParse.h>
#include <graphqlservice/GraphQLResponse.h>
#include <graphqlservice/GraphQLService.h>

static std::atomic<bool> gl_shutdown_requested{false};
static void signal_handler(int signum) {
  spdlog::warn("receive signal {}", signum);
  gl_shutdown_requested.store(true, std::memory_order_release);
}

void chrysanthemum::Application::http(const toml::table& config,
                                      uint16_t port) const {
  std::signal(SIGINT, signal_handler);
  std::signal(SIGTERM, signal_handler);

  auto hydrangea_config = config[HYDRANGEA].as_table();

  if (hydrangea_config == nullptr) {
    spdlog::error("couldn't found {} field", HYDRANGEA);
    return;
  }
  const chrysanthemum::hydrangea::Webhook hydrangea_webhook(*hydrangea_config);

  auto rabbitmq = config[RABBITMQ].as_table();
  if (rabbitmq == nullptr) {
    spdlog::warn("couldn't found {} field", RABBITMQ);
  } else {
    auto client = camellia::rabbitmq::Client::open(*rabbitmq);
    if (!client) {
      spdlog::error("{}", client.error());
      return;
    }
    std::vector<std::string> queues{
        boost::typeindex::type_id_with_cvr<palm::hydrangea::v1::Task>()
            .pretty_name(),
        boost::typeindex::type_id_with_cvr<palm::email::v1::Task>()
            .pretty_name()};
    for (const auto& it : queues) {
      const auto res = client->declare_queue(it);
      if (!res) {
        spdlog::error("{}", client.error());
        return;
      }
    }
  }

  auto context = std::make_shared<chrysanthemum::Context>(config);
  // auto graphql_query = std::make_shared<chrysanthemum::graphql::Query>(context);
  // auto graphql_mutation =
  //     std::make_shared<chrysanthemum::graphql::Mutation>(context);
  // auto graphql_service = std::make_shared<::graphql::palm::v1::Operations>(
  //   std::move(  graphql_query),std::move( graphql_mutation));

  httplib::Server server;

  {
    const std::map<std::string, std::string> mounts = {
        {"/3rd", "./node_modules"}, {"/assets", "./assets"}};

    for (const auto it : mounts) {
      spdlog::debug("mount {} => {}", it.first, it.second);
      if (!server.set_mount_point(it.first, it.second)) {
        spdlog::error("couldn't found folder {}", it.second);
      }
    }
  }
  server.set_logger([](const httplib::Request& req,
                       const httplib::Response& res) {
    auto* ctx = res.user_data.get<camellia::Session>(camellia::Session::KEY);
    if (ctx == nullptr) {
      spdlog::info("{} {} {} {}", req.version, req.method, res.status,
                   req.path);
      return;
    }
    spdlog::info("{} {} {} {} {}", req.version, req.method, res.status,
                 ctx->elapsed(), req.path);
  });
  server.set_error_logger(
      [](const httplib::Error& err, const httplib::Request* req) {
        spdlog::error("{} while processing request", httplib::to_string(err));
        if (req) {
          spdlog::error("client: {}, host: {}, request: {} {} {}",
                        req->get_header_value("X-Forwarded-For"),
                        req->get_header_value("Host"), req->method, req->path,
                        req->version);
        }
      });
  server.set_error_handler([](const auto& req, auto& res) {
    res.set_content("Internal Server Error",
                    camellia::http::content_type::TEXT_PLAIN_UTF8);
  });
  server.set_exception_handler(
      [](const auto& req, auto& res, std::exception_ptr ep) {
        try {
          std::rethrow_exception(ep);
        } catch (std::exception& ex) {
          const std::string err = ex.what();
          spdlog::error("{}", err);
          res.set_content(err, camellia::http::content_type::TEXT_PLAIN_UTF8);
        } catch (...) {
          spdlog::error(boost::current_exception_diagnostic_information());
          res.set_content("Unknown exception",
                          camellia::http::content_type::TEXT_PLAIN_UTF8);
        }

        res.status = httplib::StatusCode::InternalServerError_500;
      });

  server.set_pre_routing_handler([](const auto& req, auto& res) {
    auto token = req.get_header_value(camellia::http::header::AUTHORIZATION);
    camellia::Session ss(req);
    res.user_data.set(camellia::Session::KEY, ss);
    return httplib::Server::HandlerResponse::Unhandled;
  });

  server.Post("/api/gogs/webhooks/:id",
              [&](const httplib::Request& req, httplib::Response& res) {
                const auto client_id = req.path_params.at("id");
                spdlog::debug("call webhook gogs.{}", client_id);
                int status = hydrangea_webhook.gogs(*rabbitmq, client_id, req);

                camellia::http::Succeed ok;
                camellia::http::json(res, status, ok);
              });
  server.Post("/api/github/webhooks/:id", [&](const httplib::Request& req,
                                              httplib::Response& res) {
    const auto client_id = req.path_params.at("id");
    spdlog::debug("call webhook github.{}", client_id);
    int status = hydrangea_webhook.github(*rabbitmq, client_id, req);

    camellia::http::Succeed ok;
    camellia::http::json(res, status, ok);
  });

  std::jthread server_thread([&](std::stop_token stoken) {
    std::stop_callback stop_cb(stoken, [&server]() {
      spdlog::warn("draining active requests...");
      server.stop();
    });

    const std::string ip = "0.0.0.0";
    spdlog::info("server listening on http://{}:{}", ip, port);
    if (!server.listen(ip, port)) {
      spdlog::error("server failed to bind or stopped unexpectedly");
    }
  });
  while (!gl_shutdown_requested.load(std::memory_order_acquire)) {
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
  }
  server_thread.request_stop();
  server_thread.join();
}
