#pragma once

#include <filesystem>

#include <spdlog/spdlog.h>

namespace camellia {
inline bool is_stopped() {
  const bool ok = std::filesystem::is_regular_file(".stopped");
  if (ok) {
    spdlog::warn("stopped file exists");
  }
  return ok;
}
bool init(bool debug);
bool permission(const std::filesystem::path& file);
}  // namespace camellia
