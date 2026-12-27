#pragma once

#include <chrono>

#include <loquat.grpc.pb.h>

namespace camellia {
namespace loquat {
class Aead {
 public:
  Aead(std::shared_ptr<::grpc::Channel> channel)
      : _stub(palm::loquat::v1::AeadService::NewStub(channel)) {}
  std::optional<std::string> encrypt(const std::string& plain,
                                     const std::string& associated_data);
  std::optional<std::string> decrypt(const std::string& cipher,
                                     const std::string& associated_data);

 private:
  std::unique_ptr<palm::loquat::v1::AeadService::Stub> _stub;
};
class Mac {
 public:
  Mac(std::shared_ptr<::grpc::Channel> channel)
      : _stub(palm::loquat::v1::MacService::NewStub(channel)) {}
  std::optional<std::string> compute(const std::string& plain);
  bool verify(const std::string& code, const std::string& plain);

 private:
  std::unique_ptr<palm::loquat::v1::MacService::Stub> _stub;
};
class Jwt {
 public:
  Jwt(std::shared_ptr<::grpc::Channel> channel)
      : _stub(palm::loquat::v1::JwtService::NewStub(channel)) {}

  std::optional<std::pair<std::string, std::optional<std::string>>> verify(
      const std::string& token, const std::string& issuer,
      const std::string& audience);

  std::optional<std::string> compute(
      const std::string& issuer, const std::string& subject,
      const std::set<std::string> audiences,
      const std::optional<std::string> payload,
      const std::chrono::seconds& ttl = std::chrono::days(1));

 private:
  std::unique_ptr<palm::loquat::v1::JwtService::Stub> _stub;
};
class Argon2id {
 public:
  Argon2id(std::shared_ptr<::grpc::Channel> channel)
      : _stub(palm::loquat::v1::Argon2idService::NewStub(channel)) {}
  std::optional<std::string> compute(const std::string& password);
  bool verify(const std::string& hashed, const std::string& password);

 private:
  std::unique_ptr<palm::loquat::v1::Argon2idService::Stub> _stub;
};
}  // namespace loquat
}  // namespace camellia
