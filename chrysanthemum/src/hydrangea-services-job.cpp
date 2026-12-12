#include "chrysanthemum/hydrangea.hpp"

grpc::Status chrysanthemum::hydrangea::JobService::push(
    grpc::ServerContext* context,
    const palm::hydrangea::v1::JobPushRequest* request,
    google::protobuf::Empty* reply) {
  // TODO
  return grpc::Status::OK;
}
