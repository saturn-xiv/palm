#pragma once

#include <filesystem>
#include <string>

#include <tink/aead/aead_key_templates.h>
#include <tink/binary_keyset_reader.h>
#include <tink/binary_keyset_writer.h>
#include <tink/cleartext_keyset_handle.h>
#include <tink/internal/ssl_unique_ptr.h>
#include <tink/jwt/jwt_mac.h>
#include <tink/keyset_handle.h>
#include <tink/mac.h>
#include <tink/mac/mac_key_templates.h>

namespace loquat {
class Keyset {
 public:
  Keyset(const std::string& name) : _name(name) {}

  std::unique_ptr<crypto::tink::KeysetHandle> load(
      const google::crypto::tink::KeyTemplate& tpl);

 private:
  inline std::filesystem::path keyset() const {
    std::filesystem::path it(this->_name);
    it.replace_extension("bin");
    return it;
  }

 private:
  std::string _name;
};
}  // namespace loquat
