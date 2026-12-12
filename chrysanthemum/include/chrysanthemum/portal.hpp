#pragma once

#include "camellia/camellia.hpp"
#include "portal.grpc.pb.h"

namespace chrysanthemum {
std::string version();

namespace portal {
namespace controllers {
namespace responses {}
}  // namespace controllers
namespace env {
std::shared_ptr<camellia::redis::Client<sw::redis::Redis>> redis(
    const toml::table& config);
void postgresql(const toml::table& config);
void rabbitmq(const toml::table& config);
void seaweedfs(const toml::table& config);
void opensearch(const toml::table& config);
}  // namespace env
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
