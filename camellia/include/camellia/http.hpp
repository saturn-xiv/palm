#pragma once

#include <chrono>
#include <filesystem>

#include <grpcpp/grpcpp.h>
#include <httplib.h>
#include <spdlog/fmt/chrono.h>
#include <spdlog/spdlog.h>

namespace camellia {

struct Session {
  Session(const httplib::Request& request);
  Session(grpc::ServerContext* context);

  inline grpc::Status succeed() const {
    spdlog::info("OK {}", this->elapsed());
    return grpc::Status::OK;
  }

  inline std::chrono::milliseconds elapsed() const {
    const auto now = std::chrono::high_resolution_clock::now();
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        now - this->created_at);
  }

  std::optional<std::string> token;
  std::optional<std::string> locale;
  std::optional<std::string> client_ip;
  std::chrono::time_point<std::chrono::high_resolution_clock> created_at;

  inline static const std::string KEY = "session";
};

namespace http {
// https://developer.mozilla.org/en-US/docs/Web/HTTP/Reference/Headers/Content-Type
namespace content_type {
inline static const std::string TEXT_HTML_UTF8 = "text/html; charset=utf-8";
inline static const std::string TEXT_PLAIN_UTF8 = "text/plain; charset=utf-8";
inline static const std::string APPLICATION_JSON = "application/json";
inline static const std::string APPLICATION_XML_UTF8 =
    "application/xml; charset=utf-8";
}  // namespace content_type
namespace header {
inline static const std::string AUTHORIZATION = "Authorization";
}
inline static const std::string XML_HEADER =
    R"(<?xml version="1.0" encoding="utf-8"?>)";
}  // namespace http
}  // namespace camellia
