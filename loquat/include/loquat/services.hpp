#pragma once

#include <loquat.grpc.pb.h>
#include "loquat.pb.h"
#include "loquat/aead.hpp"
#include "loquat/jwt.hpp"
#include "loquat/mac.hpp"

namespace loquat {
class MacService final : public palm::loquat::v1::MacService::Service {
 public:
  MacService(const std::string& name) : _mac(name) {}

  grpc::Status Compute(grpc::ServerContext* context,
                       const palm::loquat::v1::MacComputeRequest* request,
                       palm::loquat::v1::MacComputeResponse* reply) override;
  grpc::Status Verify(grpc::ServerContext* context,
                      const palm::loquat::v1::MacVerifyRequest* request,
                      google::protobuf::Empty* reply) override;

 private:
  Mac _mac;
};
class AeadService final : public palm::loquat::v1::AeadService::Service {
 public:
  AeadService(const std::string& name) : _aead(name) {}

  grpc::Status Encrypt(grpc::ServerContext* context,
                       const palm::loquat::v1::AeadEncryptRequest* request,
                       palm::loquat::v1::AeadEncryptResponse* reply) override;
  grpc::Status Decrypt(grpc::ServerContext* context,
                       const palm::loquat::v1::AeadDecryptRequest* request,
                       palm::loquat::v1::AeadDecryptResponse* reply) override;

 private:
  Aead _aead;
};
class JwtService final : public palm::loquat::v1::JwtService::Service {
 public:
  JwtService(const std::string& name) : _jwt(name) {}

  grpc::Status Compute(grpc::ServerContext* context,
                       const palm::loquat::v1::JwtComputeRequest* request,
                       palm::loquat::v1::JwtComputeResponse* reply) override;
  grpc::Status Verify(grpc::ServerContext* context,
                      const palm::loquat::v1::JwtVerifyRequest* request,
                      palm::loquat::v1::JwtVerifyResponse* reply) override;

 private:
  Jwt _jwt;
};
class Argon2idService final
    : public palm::loquat::v1::Argon2idService::Service {
 public:
  grpc::Status Compute(
      grpc::ServerContext* context,
      const palm::loquat::v1::Argon2idComputeRequest* request,
      palm::loquat::v1::Argon2idComputeResponse* reply) override;
  grpc::Status Verify(grpc::ServerContext* context,
                      const palm::loquat::v1::Argon2idVerifyRequest* request,
                      google::protobuf::Empty* reply) override;

 private:
};
}  // namespace loquat
