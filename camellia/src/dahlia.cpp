#include "camellia/camellia.hpp"

palm::dahlia::v1::Subject* palm::dahlia::role(google::protobuf::Arena* arena,
                                              uint64_t id) {
  palm::dahlia::v1::Subject* it =
      google::protobuf::Arena::Create<palm::dahlia::v1::Subject>(arena);
  auto rol = it->mutable_role();
  rol->set_id(id);
  return it;
}

palm::dahlia::v1::Subject* palm::dahlia::role(google::protobuf::Arena* arena,
                                              const std::string& code) {
  palm::dahlia::v1::Subject* it =
      google::protobuf::Arena::Create<palm::dahlia::v1::Subject>(arena);
  auto rol = it->mutable_role();
  rol->set_code(code);
  return it;
}

palm::dahlia::v1::Subject* palm::dahlia::user(google::protobuf::Arena* arena,
                                              uint64_t id) {
  palm::dahlia::v1::Subject* it =
      google::protobuf::Arena::Create<palm::dahlia::v1::Subject>(arena);
  auto usr = it->mutable_user();
  usr->set_id(id);
  return it;
}

palm::dahlia::v1::Subject* palm::dahlia::user(google::protobuf::Arena* arena,
                                              const std::string& code) {
  palm::dahlia::v1::Subject* it =
      google::protobuf::Arena::Create<palm::dahlia::v1::Subject>(arena);
  auto usr = it->mutable_user();
  usr->set_code(code);
  return it;
}

palm::dahlia::Client::Client(const std::string& host, uint16_t port) {
  // TODO
}
