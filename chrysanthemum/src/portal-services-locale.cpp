#include "chrysanthemum/portal.hpp"

grpc::Status chrysanthemum::portal::LocaleService::Set(
    grpc::ServerContext* context,
    const palm::portal::v1::LocaleSetRequest* request,
    google::protobuf::Empty* reply) {
  // TODO
  return grpc::Status::OK;
}
grpc::Status chrysanthemum::portal::LocaleService::Index(
    grpc::ServerContext* context, const palm::portal::v1::Page* request,
    palm::portal::v1::LocaleIndexResponse* reply) {
  // TODO
  return grpc::Status::OK;
}
grpc::Status chrysanthemum::portal::LocaleService::ByLang(
    grpc::ServerContext* context,
    const palm::portal::v1::LocaleByLangRequest* request,
    palm::portal::v1::LocaleByLangResponse* reply) {
  // TODO
  return grpc::Status::OK;
}
