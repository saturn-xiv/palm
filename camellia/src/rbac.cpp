#include "camellia/camellia.hpp"

palm::rbac::v1::Subject* palm::rbac::role(google::protobuf::Arena* arena,
                                          uint64_t id) {
  palm::rbac::v1::Subject* it =
      google::protobuf::Arena::Create<palm::rbac::v1::Subject>(arena);
  auto rol = it->mutable_role();
  rol->set_id(id);
  return it;
}

palm::rbac::v1::Subject* palm::rbac::role(google::protobuf::Arena* arena,
                                          const std::string& code) {
  palm::rbac::v1::Subject* it =
      google::protobuf::Arena::Create<palm::rbac::v1::Subject>(arena);
  auto rol = it->mutable_role();
  rol->set_code(code);
  return it;
}

palm::rbac::v1::Subject* palm::rbac::user(google::protobuf::Arena* arena,
                                          uint64_t id) {
  palm::rbac::v1::Subject* it =
      google::protobuf::Arena::Create<palm::rbac::v1::Subject>(arena);
  auto usr = it->mutable_user();
  usr->set_id(id);
  return it;
}

palm::rbac::v1::Subject* palm::rbac::user(google::protobuf::Arena* arena,
                                          const std::string& code) {
  palm::rbac::v1::Subject* it =
      google::protobuf::Arena::Create<palm::rbac::v1::Subject>(arena);
  auto usr = it->mutable_user();
  usr->set_code(code);
  return it;
}

palm::rbac::Client::Client(const std::string& host, uint16_t port) {
  // TODO
}
