#include "camellia/camellia.hpp"
#include "chrysanthemum/hydrangea.hpp"

grpc::Status chrysanthemum::hydrangea::JobService::Report(
    grpc::ServerContext* context,
    const palm::hydrangea::v1::JobReportRequest* request,
    google::protobuf::Empty* reply) {
  spdlog::info("receive job response {} {}", request->sn(),
               request->status_code());
  {
    auto cx = this->_db->acquire();
    pqxx::work tx(cx.get());
    const auto status = chrysanthemum::hydrangea::dao::job::finish(
        tx, request->sn(), palm::to_timestamp(request->launched_at()),
        palm::to_nanoseconds(request->elapsed()), request->status_code(),
        request->stdout(), request->stderr());
    if (!status) {
      return grpc::Status(grpc::StatusCode::INTERNAL, status.error());
    }
    tx.commit();
  }
  return grpc::Status::OK;
}
