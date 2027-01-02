#pragma once

#include "camellia/cache.hpp"
#include "camellia/dahlia.hpp"
#include "camellia/fs.hpp"
#include "camellia/github.hpp"
#include "camellia/gogs.hpp"
#include "camellia/http.hpp"
#include "camellia/i18n.hpp"
#include "camellia/iso4217.hpp"
#include "camellia/loquat.hpp"
#include "camellia/marigold.hpp"
#include "camellia/queue.hpp"
#include "camellia/random.hpp"
#include "camellia/sha.hpp"
#include "portal.grpc.pb.h"

#include <chrono>
#include <concepts>

#include <boost/type_index.hpp>

#include <google/protobuf/arena.h>
#include <google/protobuf/util/time_util.h>
#include <cppcodec/base64_url_unpadded.hpp>

namespace palm {
inline std::chrono::nanoseconds to_nanoseconds(
    const google::protobuf::Duration& duration) {
  return std::chrono::nanoseconds(
      google::protobuf::util::TimeUtil::DurationToNanoseconds(duration));
  // return std::chrono::seconds(duration.seconds()) +
  //        std::chrono::nanoseconds(duration.nanos());
}
inline std::chrono::time_point<std::chrono::system_clock> to_timestamp(
    const google::protobuf::Timestamp& timestamp) {
  std::chrono::nanoseconds ns(
      google::protobuf::util::TimeUtil::TimestampToNanoseconds(timestamp));
  return std::chrono::system_clock::time_point(
      duration_cast<std::chrono::system_clock::duration>(ns));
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

}  // namespace palm

namespace camellia {
inline std::string iso8601(
    const std::chrono::time_point<std::chrono::system_clock>& tp) {
  std::string it = std::format("{:%FT%TZ}", tp);
  return it;
}

namespace gravatar {
// https://docs.gravatar.com/rest/hash/
std::string hash(const std::string& email);
// https://docs.gravatar.com/sdk/images/
std::string image(const std::string& email);
}  // namespace gravatar
}  // namespace camellia
