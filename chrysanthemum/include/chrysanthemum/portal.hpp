#pragma once

#include "chrysanthemum/env.hpp"
#include "portal.grpc.pb.h"

namespace chrysanthemum {
std::string version();

namespace portal {
class Session {
 public:
  static std::unique_ptr<Session> open();

 private:
  Session() {}
};
namespace controllers {
namespace responses {}
}  // namespace controllers

namespace dao {
std::string version(pqxx::work& tx);
std::string timestamp(pqxx::work& tx);
}  // namespace dao

class SiteService final : public palm::portal::v1::SiteService::Service {
 public:
  grpc::Status Heartbeat(
      grpc::ServerContext* context, const google::protobuf::Empty* request,
      palm::portal::v1::SiteHeartbeatResponse* reply) override;

 private:
};

class UserService final : public palm::portal::v1::UserService::Service {
 public:
  grpc::Status SignOut(grpc::ServerContext* context,
                       const google::protobuf::Empty* request,
                       google::protobuf::Empty* reply) override;
  grpc::Status Lock(grpc::ServerContext* context,
                    const palm::portal::v1::IdRequest* request,
                    google::protobuf::Empty* reply) override;
  grpc::Status Unlock(grpc::ServerContext* context,
                      const palm::portal::v1::IdRequest* request,
                      google::protobuf::Empty* reply) override;
  grpc::Status Disable(grpc::ServerContext* context,
                       const palm::portal::v1::IdRequest* request,
                       google::protobuf::Empty* reply) override;
  grpc::Status Enable(grpc::ServerContext* context,
                      const palm::portal::v1::IdRequest* request,
                      google::protobuf::Empty* reply) override;
  grpc::Status SetProfile(
      grpc::ServerContext* context,
      const palm::portal::v1::UserSetProfileRequest* request,
      google::protobuf::Empty* reply) override;
  grpc::Status Logs(grpc::ServerContext* context,
                    const palm::portal::v1::Page* request,
                    palm::portal::v1::UserLogsResponse* reply) override;
  grpc::Status Index(grpc::ServerContext* context,
                     const palm::portal::v1::Page* request,
                     palm::portal::v1::UserIndexResponse* reply) override;

 private:
};
class UserByEmailService final
    : public palm::portal::v1::UserByEmailService::Service {
 public:
  grpc::Status SignIn(grpc::ServerContext* context,
                      const palm::portal::v1::UserByEmailSignInRequest* request,
                      palm::portal::v1::UserSignInResponse* reply) override;
  grpc::Status SignUp(grpc::ServerContext* context,
                      const palm::portal::v1::UserByEmailSignUpRequest* request,
                      google::protobuf::Empty* reply) override;
  grpc::Status ConfirmByEmail(
      grpc::ServerContext* context,
      const palm::portal::v1::UserByEmailRequest* request,
      google::protobuf::Empty* reply) override;
  grpc::Status UnlockByEMail(
      grpc::ServerContext* context,
      const palm::portal::v1::UserByEmailRequest* request,
      google::protobuf::Empty* reply) override;
  grpc::Status ConfirmByToken(
      grpc::ServerContext* context,
      const palm::portal::v1::UserByEmailTokenRequest* request,
      google::protobuf::Empty* reply) override;
  grpc::Status UnlockByToken(
      grpc::ServerContext* context,
      const palm::portal::v1::UserByEmailTokenRequest* request,
      google::protobuf::Empty* reply) override;
  grpc::Status ForgotPassword(
      grpc::ServerContext* context,
      const palm::portal::v1::UserByEmailRequest* request,
      google::protobuf::Empty* reply) override;
  grpc::Status ResetPassword(
      grpc::ServerContext* context,
      const palm::portal::v1::UserByEmailResetPasswordRequest* request,
      google::protobuf::Empty* reply) override;
  grpc::Status ChangePassword(
      grpc::ServerContext* context,
      const palm::portal::v1::UserByEmailChangePasswordRequest* request,
      google::protobuf::Empty* reply) override;
  grpc::Status SetPassword(
      grpc::ServerContext* context,
      const palm::portal::v1::UserByEmailSetPasswordRequest* request,
      google::protobuf::Empty* reply) override;
  grpc::Status Confirm(grpc::ServerContext* context,
                       const palm::portal::v1::IdRequest* request,
                       google::protobuf::Empty* reply) override;
  grpc::Status Lock(grpc::ServerContext* context,
                    const palm::portal::v1::IdRequest* request,
                    google::protobuf::Empty* reply) override;
  grpc::Status Unlock(grpc::ServerContext* context,
                      const palm::portal::v1::IdRequest* request,
                      google::protobuf::Empty* reply) override;
  grpc::Status Disable(grpc::ServerContext* context,
                       const palm::portal::v1::IdRequest* request,
                       google::protobuf::Empty* reply) override;
  grpc::Status Enable(grpc::ServerContext* context,
                      const palm::portal::v1::IdRequest* request,
                      google::protobuf::Empty* reply) override;
  grpc::Status Index(
      grpc::ServerContext* context, const palm::portal::v1::Page* request,
      palm::portal::v1::UserByEmailIndexResponse* reply) override;

 private:
};
class UserBySmsService final
    : public palm::portal::v1::UserBySmsService::Service {
 public:
 private:
};
class UserByGoogleOauth2Service final
    : public palm::portal::v1::UserByGoogleOauth2Service::Service {
 public:
 private:
};
class UserByWechatOauth2Service final
    : public palm::portal::v1::UserByWechatOauth2Service::Service {
 public:
 private:
};
class UserByWechatMiniProgramService final
    : public palm::portal::v1::UserByWechatMiniProgramService::Service {
 public:
 private:
};
class LocaleService final : public palm::portal::v1::LocaleService::Service {
 public:
  grpc::Status Set(grpc::ServerContext* context,
                   const palm::portal::v1::LocaleSetRequest* request,
                   google::protobuf::Empty* reply) override;
  grpc::Status Index(grpc::ServerContext* context,
                     const palm::portal::v1::Page* request,
                     palm::portal::v1::LocaleIndexResponse* reply) override;
  grpc::Status ByLang(grpc::ServerContext* context,
                      const palm::portal::v1::LocaleByLangRequest* request,
                      palm::portal::v1::LocaleByLangResponse* reply) override;

 private:
};
class AttachmentService final
    : public palm::portal::v1::AttachmentService::Service {
 public:
 private:
};
class TagService final : public palm::portal::v1::TagService::Service {
 public:
 private:
};
class CategoryService final
    : public palm::portal::v1::CategoryService::Service {
 public:
 private:
};
class ShortLinkService final
    : public palm::portal::v1::ShortLinkService::Service {
 public:
 private:
};
class VoteService final : public palm::portal::v1::VoteService::Service {
 public:
 private:
};
class CommentService final : public palm::portal::v1::CommentService::Service {
 public:
  grpc::Status Index(grpc::ServerContext* context,
                     const palm::portal::v1::Page* request,
                     palm::portal::v1::CommentIndexResponse* reply) override;

 private:
};
}  // namespace portal
}  // namespace chrysanthemum
