#pragma once

#include <string>

namespace camellia {
namespace http {
// https://developer.mozilla.org/en-US/docs/Web/HTTP/Reference/Headers/Content-Type
namespace content_type {
inline static const std::string TEXT_HTML_UTF8 = "text/html; charset=utf-8";
inline static const std::string TEXT_PLAIN_UTF8 = "text/plain; charset=utf-8";
inline static const std::string APPLICATION_JSON = "application/json";
inline static const std::string APPLICATION_XML_UTF8 =
    "application/xml; charset=utf-8";
inline static const std::string APPLICATION_PROTOBUF = "application/protobuf";
}  // namespace content_type
namespace header {
inline static const std::string AUTHORIZATION = "Authorization";
}
inline static const std::string XML_HEADER =
    R"(<?xml version="1.0" encoding="utf-8"?>)";
}  // namespace http
}  // namespace camellia
