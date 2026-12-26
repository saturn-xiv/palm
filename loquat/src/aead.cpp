#include "loquat/aead.hpp"
#include "./keyset.hpp"

#include <memory>
#include <mutex>

#include <spdlog/spdlog.h>
#include <tink/aead.h>
#include <tink/aead/aead_config.h>
#include <tink/aead/aes_gcm_key_manager.h>

static std::mutex gl_locker;

static std::unique_ptr<crypto::tink::Aead> load_keyset(
    const std::string& name) {
  const std::lock_guard<std::mutex> lock(gl_locker);

  loquat::Keyset keyset(name);
  auto handle = keyset.load(crypto::tink::AeadKeyTemplates::Aes256Gcm());
  auto aes_r = handle->GetPrimitive<crypto::tink::Aead>(
      crypto::tink::ConfigGlobalRegistry());
  {
    const auto status = aes_r.status();
    if (!status.ok()) {
      spdlog::error("{}", status.message());
      return nullptr;
    }
  }
  auto aes = std::move(aes_r.value());
  return aes;
}

std::optional<std::string> loquat::Aead::encrypt(
    const std::string& plain, const std::string& associated_data) const {
  auto aes = load_keyset(this->_name);
  auto cipher_r = aes->Encrypt(plain, associated_data);
  {
    const auto status = cipher_r.status();
    if (!status.ok()) {
      spdlog::error("{}", status.message());
      return std::nullopt;
    }
  }
  auto code = std::move(cipher_r.value());
  return code;
}

std::optional<std::string> loquat::Aead::decrypt(
    const std::string& cipher, const std::string& associated_data) const {
  auto aes = load_keyset(this->_name);
  auto plain_r = aes->Decrypt(cipher, associated_data);
  {
    const auto status = plain_r.status();
    if (!status.ok()) {
      spdlog::error("{}", status.message());
      return std::nullopt;
    }
  }
  auto plain = std::move(plain_r.value());
  return plain;
}
