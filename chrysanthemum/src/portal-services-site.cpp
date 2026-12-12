#include "chrysanthemum/portal.hpp"
#include "palm/version.hpp"

grpc::Status chrysanthemum::portal::SiteService::heartbeat(
    grpc::ServerContext* context, const google::protobuf::Empty* request,
    palm::portal::v1::SiteHeartbeatResponse* reply) {
  spdlog::info("call {}", __PRETTY_FUNCTION__);
  const auto _startup = std::chrono::high_resolution_clock::now();

  reply->set_version(palm::GIT_VERSION);
  reply->set_build_time(palm::BUILD_TIME);
  {
    auto now = google::protobuf::util::TimeUtil::GetCurrentTime();
    auto it = reply->mutable_created_at();
    it->set_seconds(now.seconds());
    it->set_nanos(now.nanos());
    std::this_thread::sleep_for(std::chrono::milliseconds(150));
  }
  return palm::succeed(_startup);
}
