#pragma once

#include "camellia/cache.hpp"
#include "camellia/fs.hpp"
#include "camellia/github.hpp"
#include "camellia/gogs.hpp"
#include "camellia/http.hpp"
#include "camellia/i18n.hpp"
#include "camellia/iso4217.hpp"
#include "camellia/keyset.hpp"
#include "camellia/queue.hpp"
#include "camellia/random.hpp"
#include "camellia/sha.hpp"
#include "cups.grpc.pb.h"
#include "email.grpc.pb.h"
#include "rbac.grpc.pb.h"
#include "sms.grpc.pb.h"
#include "tex.grpc.pb.h"
#include "wechatpay.grpc.pb.h"

#include <concepts>

#include <boost/type_index.hpp>

#include <google/protobuf/arena.h>
#include <google/protobuf/util/time_util.h>
#include <cppcodec/base64_url_unpadded.hpp>

namespace palm {
inline grpc::Status succeed(
    const std::chrono::time_point<std::chrono::high_resolution_clock>&
        startup) {
  const auto shutdown = std::chrono::high_resolution_clock::now();
  const auto elapsed =
      std::chrono::duration_cast<std::chrono::milliseconds>(shutdown - startup);
  spdlog::info("OK {}", elapsed);
  return grpc::Status::OK;
}

template <std::derived_from<google::protobuf::Message> T>
bool from_string(T* message, const std::string payload) {
  std::vector<uint8_t> buf = cppcodec::base64_url_unpadded::decode(payload);
  return message->ParseFromArray(buf.data(), static_cast<int>(buf.size()));
  // std::string buf(tmp.begin(), tmp.end());
  // return message->ParseFromString(buf);
}

template <std::derived_from<google::protobuf::Message> T>
std::optional<std::string> to_string(T* message) {
  // std::string it;
  // if (message->SerializeToString(&it)) {
  //   return {cppcodec::base64_url_unpadded::encode(it)};
  // }
  const size_t len = message->ByteSizeLong();
  std::vector<uint8_t> buf(len);
  if (message->SerializeToArray(buf.data(), static_cast<int>(len))) {
    return {cppcodec::base64_url_unpadded::encode(buf)};
  }
  spdlog::error("failed to serial message {}",
                boost::typeindex::type_id_with_cvr<T>().pretty_name());
  return std::nullopt;
}

namespace rbac {
palm::rbac::v1::Subject* role(google::protobuf::Arena* arena, uint64_t id);
palm::rbac::v1::Subject* role(google::protobuf::Arena* arena,
                              const std::string& code);
palm::rbac::v1::Subject* user(google::protobuf::Arena* arena, uint64_t id);
palm::rbac::v1::Subject* user(google::protobuf::Arena* arena,
                              const std::string& code);
template <typename T>
palm::rbac::v1::Object* object(google::protobuf::Arena* arena) {
  palm::rbac::v1::Object* it =
      google::protobuf::Arena::Create<palm::rbac::v1::Object>(arena);
  it->set_type(boost::typeindex::type_id_with_cvr<T>().pretty_name());
  it->mutable_all();
  return it;
}
template <typename T>
palm::rbac::v1::Object* object(google::protobuf::Arena* arena, uint64_t id) {
  palm::rbac::v1::Object* it =
      google::protobuf::Arena::Create<palm::rbac::v1::Object>(arena);
  it->set_type(boost::typeindex::type_id_with_cvr<T>().pretty_name());
  it->set_id(id);
  return it;
}
template <typename T>
palm::rbac::v1::Object* object(google::protobuf::Arena* arena,
                               const std::string& code) {
  palm::rbac::v1::Object* it =
      google::protobuf::Arena::Create<palm::rbac::v1::Object>(arena);
  it->set_type(boost::typeindex::type_id_with_cvr<T>().pretty_name());
  it->set_code(code);
  return it;
}

class Client {
 public:
  Client(const std::string& host, uint16_t port);
};
}  // namespace rbac
}  // namespace palm

namespace camellia {

namespace gravatar {
// https://docs.gravatar.com/rest/hash/
std::string hash(const std::string& email);
// https://docs.gravatar.com/sdk/images/
std::string image(const std::string& email);
}  // namespace gravatar
}  // namespace camellia
