#include "camellia/http.hpp"
#include "camellia/keyset.hpp"

#include <boost/algorithm/string.hpp>

static inline std::optional<std::string> detect_token(const std::string& auth) {
  if (auth.starts_with(camellia::Jwt::BEARER)) {
    const std::string it =
        boost::algorithm::erase_head_copy(auth, camellia::Jwt::BEARER.size());
    return {it};
  }
  return std::nullopt;
}

camellia::Session::Session(const httplib::Request& request)
    : created_at(std::chrono::high_resolution_clock::now()),
      token(detect_token(
          request.get_header_value(camellia::http::header::AUTHORIZATION))) {
  // TODO client_ip locale
}
camellia::Session::Session(grpc::ServerContext* context)
    : created_at(std::chrono::high_resolution_clock::now()) {
  const auto metadata = context->client_metadata();
  auto it = metadata.find(
      boost::algorithm::to_lower_copy(camellia::http::header::AUTHORIZATION));
  if (it != metadata.end()) {
    std::string auth(it->second.begin(), it->second.end());
    this->token = detect_token(auth);
  }
  // TODO
}
