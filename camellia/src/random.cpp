#include "camellia/random.hpp"

#include <algorithm>
#include <chrono>
#include <climits>
#include <format>
#include <random>
#include <ranges>
#include <string_view>

#include <boost/uuid/uuid.hpp>
#include <boost/uuid/uuid_generators.hpp>
#include <boost/uuid/uuid_io.hpp>

std::string camellia::timestamp() {
  auto now = std::chrono::system_clock::now();
  auto now_sec = std::chrono::floor<std::chrono::seconds>(now);
  std::chrono::zoned_time local_sec{std::chrono::current_zone(), now_sec};
  auto us = std::chrono::duration_cast<std::chrono::microseconds>(now - now_sec)
                .count();
  const std::string it = std::format("{:%Y%m%d%H%M%S}{:06}", local_sec, us);
  return it;
}

std::string camellia::uuid() {
  thread_local boost::uuids::random_generator gen;
  boost::uuids::uuid it = gen();
  return boost::uuids::to_string(it);
}

std::vector<uint8_t> camellia::random::bytes(size_t len) {
  thread_local std::random_device rd;
  thread_local std::independent_bits_engine<std::mt19937, CHAR_BIT, uint8_t>
      gen(rd());
  std::vector<uint8_t> buf(len);
  std::ranges::generate(buf, [] { return static_cast<uint8_t>(gen()); });
  return buf;
}

std::string camellia::random::alphanumeric(size_t len) {
  static constexpr std::string_view CHARSET =
      "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";

  thread_local std::mt19937 rng{std::random_device{}()};
  std::uniform_int_distribution<std::size_t> dist(0, CHARSET.size() - 1);

  return std::views::iota(0uz, len) |
         std::views::transform([&](auto) { return CHARSET[dist(rng)]; }) |
         std::ranges::to<std::string>();
}
