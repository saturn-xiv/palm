#pragma once

#include "chrysanthemum/env.hpp"
#include "portal.grpc.pb.h"

namespace chrysanthemum {
std::string version();

namespace portal {
class Session {
 public:
  static std::unique_ptr<Session> open();

 private:
  Session() {}
};
namespace controllers {
namespace responses {}
}  // namespace controllers

namespace dao {
std::string version(pqxx::work& tx);
std::string timestamp(pqxx::work& tx);
}  // namespace dao

class SiteService final : public palm::portal::v1::Site::Service {
 public:
  grpc::Status heartbeat(
      grpc::ServerContext* context, const google::protobuf::Empty* request,
      palm::portal::v1::SiteHeartbeatResponse* reply) override;

 private:
};

}  // namespace portal
}  // namespace chrysanthemum
