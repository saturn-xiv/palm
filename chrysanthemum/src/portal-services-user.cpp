#include "chrysanthemum/portal.hpp"

grpc::Status chrysanthemum::portal::UserService::SignOut(
    grpc::ServerContext* context, const google::protobuf::Empty* request,
    google::protobuf::Empty* reply) {
  // TODO
  return grpc::Status::OK;
}
grpc::Status chrysanthemum::portal::UserService::Lock(
    grpc::ServerContext* context, const palm::portal::v1::IdRequest* request,
    google::protobuf::Empty* reply) {
  // TODO
  return grpc::Status::OK;
}
grpc::Status chrysanthemum::portal::UserService::Unlock(
    grpc::ServerContext* context, const palm::portal::v1::IdRequest* request,
    google::protobuf::Empty* reply) {
  // TODO
  return grpc::Status::OK;
}
grpc::Status chrysanthemum::portal::UserService::Disable(
    grpc::ServerContext* context, const palm::portal::v1::IdRequest* request,
    google::protobuf::Empty* reply) {
  // TODO
  return grpc::Status::OK;
}
grpc::Status chrysanthemum::portal::UserService::Enable(
    grpc::ServerContext* context, const palm::portal::v1::IdRequest* request,
    google::protobuf::Empty* reply) {
  // TODO
  return grpc::Status::OK;
}
grpc::Status chrysanthemum::portal::UserService::SetProfile(
    grpc::ServerContext* context,
    const palm::portal::v1::UserSetProfileRequest* request,
    google::protobuf::Empty* reply) {
  // TODO
  return grpc::Status::OK;
}
grpc::Status chrysanthemum::portal::UserService::Logs(
    grpc::ServerContext* context, const palm::portal::v1::Page* request,
    palm::portal::v1::UserLogsResponse* reply) {
  // TODO
  return grpc::Status::OK;
}
grpc::Status chrysanthemum::portal::UserService::Index(
    grpc::ServerContext* context, const palm::portal::v1::Page* request,
    palm::portal::v1::UserIndexResponse* reply) {
  // TODO
  return grpc::Status::OK;
}
