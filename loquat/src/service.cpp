#include "loquat/argon2.hpp"
#include "loquat/services.hpp"

#include <spdlog/spdlog.h>

grpc::Status loquat::MacService::Compute(
    grpc::ServerContext* context,
    const palm::loquat::v1::MacComputeRequest* request,
    palm::loquat::v1::MacComputeResponse* reply) {
  spdlog::info("call {}", __PRETTY_FUNCTION__);
  const auto res = this->_mac.compute(request->plain());
  if (!res) {
    return grpc::Status(grpc::StatusCode::INVALID_ARGUMENT, "");
  }
  reply->set_code(res.value());
  return grpc::Status::OK;
}
grpc::Status loquat::MacService::Verify(
    grpc::ServerContext* context,
    const palm::loquat::v1::MacVerifyRequest* request,
    google::protobuf::Empty* reply) {
  spdlog::info("call {}", __PRETTY_FUNCTION__);
  if (!this->_mac.verify(request->code(), request->plain())) {
    return grpc::Status(grpc::StatusCode::INVALID_ARGUMENT, "");
  }
  return grpc::Status::OK;
}
grpc::Status loquat::AeadService::Encrypt(
    grpc::ServerContext* context,
    const palm::loquat::v1::AeadEncryptRequest* request,
    palm::loquat::v1::AeadEncryptResponse* reply) {
  spdlog::info("call {}", __PRETTY_FUNCTION__);
  const auto res =
      this->_aead.encrypt(request->plain(), request->associated_data());
  if (!res) {
    return grpc::Status(grpc::StatusCode::INVALID_ARGUMENT, "");
  }
  reply->set_cipher(res.value());
  return grpc::Status::OK;
}
grpc::Status loquat::AeadService::Decrypt(
    grpc::ServerContext* context,
    const palm::loquat::v1::AeadDecryptRequest* request,
    palm::loquat::v1::AeadDecryptResponse* reply) {
  spdlog::info("call {}", __PRETTY_FUNCTION__);
  const auto res =
      this->_aead.decrypt(request->cipher(), request->associated_data());
  if (!res) {
    return grpc::Status(grpc::StatusCode::INVALID_ARGUMENT, "");
  }
  reply->set_plain(res.value());
  return grpc::Status::OK;
}
grpc::Status loquat::JwtService::Compute(
    grpc::ServerContext* context,
    const palm::loquat::v1::JwtComputeRequest* request,
    palm::loquat::v1::JwtComputeResponse* reply) {
  spdlog::info("call {}", __PRETTY_FUNCTION__);
  std::set<std::string> audiences(request->audiences().begin(),
                                  request->audiences().end());

  const auto res = this->_jwt.compute(
      request->has_jwt_id() ? std::optional<std::string>(request->jwt_id())
                            : std::nullopt,
      request->has_key_id() ? std::optional<std::string>(request->key_id())
                            : std::nullopt,
      request->issuer(), request->subject(), audiences,
      request->issued_at().seconds(), request->not_before().seconds(),
      request->expired_at().seconds(),
      request->has_payload() ? std::optional<std::string>(request->payload())
                             : std::nullopt);
  if (!res) {
    return grpc::Status(grpc::StatusCode::INVALID_ARGUMENT, "");
  }
  reply->set_token(res.value());
  return grpc::Status::OK;
}
grpc::Status loquat::JwtService::Verify(
    grpc::ServerContext* context,
    const palm::loquat::v1::JwtVerifyRequest* request,
    palm::loquat::v1::JwtVerifyResponse* reply) {
  spdlog::info("call {}", __PRETTY_FUNCTION__);
  const auto res = this->_jwt.verify(request->token(), request->issuer(),
                                     request->audience());
  if (!res) {
    return grpc::Status(grpc::StatusCode::INVALID_ARGUMENT, "");
  }
  reply->set_subject(res->first);
  if (res->second) {
    reply->set_payload(res->second.value());
  }
  return grpc::Status::OK;
}
grpc::Status loquat::Argon2idService::Compute(
    grpc::ServerContext* context,
    const palm::loquat::v1::Argon2idComputeRequest* request,
    palm::loquat::v1::Argon2idComputeResponse* reply) {
  spdlog::info("call {}", __PRETTY_FUNCTION__);
  const auto res = loquat::argon2id::compute(request->password());
  if (!res) {
    return grpc::Status(grpc::StatusCode::INTERNAL, "");
  }
  reply->set_hashed(res.value());
  return grpc::Status::OK;
}
grpc::Status loquat::Argon2idService::Verify(
    grpc::ServerContext* context,
    const palm::loquat::v1::Argon2idVerifyRequest* request,
    google::protobuf::Empty* reply) {
  spdlog::info("call {}", __PRETTY_FUNCTION__);
  if (!loquat::argon2id::verify(request->hashed(), request->password())) {
    return grpc::Status(grpc::StatusCode::INVALID_ARGUMENT, "");
  }
  return grpc::Status::OK;
}
