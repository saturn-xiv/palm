#include "chrysanthemum/hydrangea.hpp"

grpc::Status chrysanthemum::hydrangea::JobService::Report(
    grpc::ServerContext* context,
    const palm::hydrangea::v1::JobReportRequest* request,
    google::protobuf::Empty* reply) {
  spdlog::info("receive job response {} {}", request->sn(),
               request->status_code());
  return grpc::Status::OK;
}
