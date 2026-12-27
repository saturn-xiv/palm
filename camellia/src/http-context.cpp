#include "camellia/http.hpp"
#include "loquat/jwt.hpp"

camellia::Session::Session(const httplib::Request& request)
    : created_at(std::chrono::high_resolution_clock::now()),
      token(loquat::Jwt::token(request)) {
  // TODO client_ip locale
}
camellia::Session::Session(grpc::ServerContext* context)
    : created_at(std::chrono::high_resolution_clock::now()),
      token(loquat::Jwt::token(context)) {
  // TODO
}
