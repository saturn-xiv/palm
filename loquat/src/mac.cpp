#include "loquat/mac.hpp"
#include "./keyset.hpp"

#include <memory>
#include <mutex>

#include <spdlog/spdlog.h>

static std::mutex gl_locker;

static std::unique_ptr<crypto::tink::Mac> load_keyset(const std::string& name) {
  const std::lock_guard<std::mutex> lock(gl_locker);

  loquat::Keyset keyset(name);
  auto handle = keyset.load(crypto::tink::MacKeyTemplates::HmacSha512());
  auto mac_r = handle->GetPrimitive<crypto::tink::Mac>(
      crypto::tink::ConfigGlobalRegistry());
  {
    const auto status = mac_r.status();
    if (!status.ok()) {
      spdlog::error("{}", status.message());
      return nullptr;
    }
  }
  auto mac = std::move(mac_r.value());
  return mac;
}

std::optional<std::string> loquat::Mac::compute(
    const std::string& plain) const {
  auto mac = load_keyset(this->_name);
  auto code_r = mac->ComputeMac(plain);
  {
    const auto status = code_r.status();
    if (!status.ok()) {
      spdlog::error("{}", status.message());
      return std::nullopt;
    }
  }
  auto code = std::move(code_r.value());
  return code;
}

bool loquat::Mac::verify(const std::string& code,
                         const std::string& plain) const {
  auto mac = load_keyset(this->_name);
  auto status = mac->VerifyMac(code, plain);
  if (status.ok()) {
    return true;
  }
  spdlog::error("{}", status.message());
  return false;
}
