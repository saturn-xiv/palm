#pragma once

#include "camellia/mime.hpp"

#include <chrono>
#include <filesystem>

#include <grpcpp/grpcpp.h>
#include <httplib.h>
#include <spdlog/fmt/chrono.h>
#include <spdlog/fmt/ranges.h>
#include <spdlog/spdlog.h>
#include <inja/inja.hpp>

namespace nlohmann {
template <typename Clock, typename Duration>
struct adl_serializer<std::chrono::time_point<Clock, Duration>> {
  static void to_json(nlohmann::json& j,
                      const std::chrono::time_point<Clock, Duration>& o) {
    j = std::format("{:%FT%T%z}", o);
  }

  static void from_json(const nlohmann::json& j,
                        std::chrono::time_point<Clock, Duration>& o) {
    const std::string s = j.get<std::string>();
    std::istringstream in{s};
    in >> std::chrono::parse("%FT%T%z", o);
    if (in.fail()) {
      spdlog::error("failed to parse {}", s);
    }
  }
};
}  // namespace nlohmann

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
struct Succeed {
  Succeed() : created_at(std::chrono::high_resolution_clock::now()) {}
  std::chrono::time_point<std::chrono::high_resolution_clock> created_at;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Succeed, created_at)

template <typename T>
void json(httplib::Response& res, int status, const T& obj) {
  nlohmann::json body;
  nlohmann::to_json(body, obj);
  res.status = status;
  res.set_content(body.dump(), camellia::http::content_type::APPLICATION_JSON);
}

template <typename T>
void json(httplib::Response& res, const T& obj) {
  camellia::http::json(res, httplib::StatusCode::OK_200, obj);
}
}  // namespace http

}  // namespace camellia
