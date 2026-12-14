#include "chrysanthemum/portal.hpp"

grpc::Status chrysanthemum::portal::UserByEmailService::SignIn(
    grpc::ServerContext* context,
    const palm::portal::v1::UserByEmailSignInRequest* request,
    palm::portal::v1::UserSignInResponse* reply) {
  // TODO
  return grpc::Status::OK;
}
grpc::Status chrysanthemum::portal::UserByEmailService::SignUp(
    grpc::ServerContext* context,
    const palm::portal::v1::UserByEmailSignUpRequest* request,
    google::protobuf::Empty* reply) {
  // TODO
  return grpc::Status::OK;
}
grpc::Status chrysanthemum::portal::UserByEmailService::ConfirmByEmail(
    grpc::ServerContext* context,
    const palm::portal::v1::UserByEmailRequest* request,
    google::protobuf::Empty* reply) {
  // TODO
  return grpc::Status::OK;
}
grpc::Status chrysanthemum::portal::UserByEmailService::UnlockByEMail(
    grpc::ServerContext* context,
    const palm::portal::v1::UserByEmailRequest* request,
    google::protobuf::Empty* reply) {
  // TODO
  return grpc::Status::OK;
}
grpc::Status chrysanthemum::portal::UserByEmailService::ConfirmByToken(
    grpc::ServerContext* context,
    const palm::portal::v1::UserByEmailTokenRequest* request,
    google::protobuf::Empty* reply) {
  // TODO
  return grpc::Status::OK;
}
grpc::Status chrysanthemum::portal::UserByEmailService::UnlockByToken(
    grpc::ServerContext* context,
    const palm::portal::v1::UserByEmailTokenRequest* request,
    google::protobuf::Empty* reply) {
  // TODO
  return grpc::Status::OK;
}
grpc::Status chrysanthemum::portal::UserByEmailService::ForgotPassword(
    grpc::ServerContext* context,
    const palm::portal::v1::UserByEmailRequest* request,
    google::protobuf::Empty* reply) {
  // TODO
  return grpc::Status::OK;
}
grpc::Status chrysanthemum::portal::UserByEmailService::ResetPassword(
    grpc::ServerContext* context,
    const palm::portal::v1::UserByEmailResetPasswordRequest* request,
    google::protobuf::Empty* reply) {
  // TODO
  return grpc::Status::OK;
}
grpc::Status chrysanthemum::portal::UserByEmailService::ChangePassword(
    grpc::ServerContext* context,
    const palm::portal::v1::UserByEmailChangePasswordRequest* request,
    google::protobuf::Empty* reply) {
  // TODO
  return grpc::Status::OK;
}
grpc::Status chrysanthemum::portal::UserByEmailService::SetPassword(
    grpc::ServerContext* context,
    const palm::portal::v1::UserByEmailSetPasswordRequest* request,
    google::protobuf::Empty* reply) {
  // TODO
  return grpc::Status::OK;
}
grpc::Status chrysanthemum::portal::UserByEmailService::Confirm(
    grpc::ServerContext* context, const palm::portal::v1::IdRequest* request,
    google::protobuf::Empty* reply) {
  // TODO
  return grpc::Status::OK;
}
grpc::Status chrysanthemum::portal::UserByEmailService::Lock(
    grpc::ServerContext* context, const palm::portal::v1::IdRequest* request,
    google::protobuf::Empty* reply) {
  // TODO
  return grpc::Status::OK;
}
grpc::Status chrysanthemum::portal::UserByEmailService::Unlock(
    grpc::ServerContext* context, const palm::portal::v1::IdRequest* request,
    google::protobuf::Empty* reply) {
  // TODO
  return grpc::Status::OK;
}
grpc::Status chrysanthemum::portal::UserByEmailService::Disable(
    grpc::ServerContext* context, const palm::portal::v1::IdRequest* request,
    google::protobuf::Empty* reply) {
  // TODO
  return grpc::Status::OK;
}
grpc::Status chrysanthemum::portal::UserByEmailService::Enable(
    grpc::ServerContext* context, const palm::portal::v1::IdRequest* request,
    google::protobuf::Empty* reply) {
  // TODO
  return grpc::Status::OK;
}
grpc::Status chrysanthemum::portal::UserByEmailService::Index(
    grpc::ServerContext* context, const palm::portal::v1::Page* request,
    palm::portal::v1::UserByEmailIndexResponse* reply) {
  // TODO
  return grpc::Status::OK;
}
