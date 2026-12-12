#pragma once

#include "chrysanthemum/portal.hpp"
#include "hydrangea.grpc.pb.h"

namespace chrysanthemum {
namespace hydrangea {

class StashService final : public palm::hydrangea::v1::Stash::Service {
 public:
 private:
};
class JobService final : public palm::hydrangea::v1::Job::Service {
 public:
  grpc::Status push(grpc::ServerContext* context,
                    const palm::hydrangea::v1::JobPushRequest* request,
                    google::protobuf::Empty* reply) override;

 private:
};
}  // namespace hydrangea
}  // namespace chrysanthemum
