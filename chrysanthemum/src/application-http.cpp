#include "chrysanthemum/accounting.hpp"
#include "chrysanthemum/application.hpp"
#include "chrysanthemum/cms.hpp"
#include "chrysanthemum/curricula.hpp"
#include "chrysanthemum/forum.hpp"
#include "chrysanthemum/hydrangea.hpp"
#include "palm/version.hpp"

#include <boost/exception/diagnostic_information.hpp>

void chrysanthemum::Application::http(const std::filesystem::path& config_file,
                                      uint16_t port) const {
  spdlog::debug("load configuration from {}", config_file.string());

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

  const std::string listening_ip = "0.0.0.0";
  spdlog::info("server listening on http://{}:{}", listening_ip, port);
  server.listen(listening_ip, port);
}
