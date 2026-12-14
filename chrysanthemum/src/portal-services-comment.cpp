#include "chrysanthemum/portal.hpp"

grpc::Status chrysanthemum::portal::CommentService::Index(
    grpc::ServerContext* context, const palm::portal::v1::Page* request,
    palm::portal::v1::CommentIndexResponse* reply) {
  // TODO
  return grpc::Status::OK;
}
