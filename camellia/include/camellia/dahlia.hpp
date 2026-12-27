#pragma once

#include <boost/type_index.hpp>

#include <dahlia.grpc.pb.h>

namespace palm {
namespace dahlia {
palm::dahlia::v1::Subject* role(google::protobuf::Arena* arena, uint64_t id);
palm::dahlia::v1::Subject* role(google::protobuf::Arena* arena,
                                const std::string& code);
palm::dahlia::v1::Subject* user(google::protobuf::Arena* arena, uint64_t id);
palm::dahlia::v1::Subject* user(google::protobuf::Arena* arena,
                                const std::string& code);
template <typename T>
palm::dahlia::v1::Object* object(google::protobuf::Arena* arena) {
  palm::dahlia::v1::Object* it =
      google::protobuf::Arena::Create<palm::dahlia::v1::Object>(arena);
  it->set_type(boost::typeindex::type_id_with_cvr<T>().pretty_name());
  it->mutable_all();
  return it;
}
template <typename T>
palm::dahlia::v1::Object* object(google::protobuf::Arena* arena, uint64_t id) {
  palm::dahlia::v1::Object* it =
      google::protobuf::Arena::Create<palm::dahlia::v1::Object>(arena);
  it->set_type(boost::typeindex::type_id_with_cvr<T>().pretty_name());
  it->set_id(id);
  return it;
}
template <typename T>
palm::dahlia::v1::Object* object(google::protobuf::Arena* arena,
                                 const std::string& code) {
  palm::dahlia::v1::Object* it =
      google::protobuf::Arena::Create<palm::dahlia::v1::Object>(arena);
  it->set_type(boost::typeindex::type_id_with_cvr<T>().pretty_name());
  it->set_code(code);
  return it;
}

}  // namespace dahlia
}  // namespace palm

namespace camellia {
namespace dahlia {
class Client {
 public:
  Client(std::shared_ptr<grpc::Channel> channel)
      : _stub(palm::dahlia::v1::EnforcerService::NewStub(channel)) {}

 private:
  std::unique_ptr<palm::dahlia::v1::EnforcerService::Stub> _stub;
};
}  // namespace dahlia
}  // namespace camellia
