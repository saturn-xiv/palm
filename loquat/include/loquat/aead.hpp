#pragma once

#include <optional>
#include <string>

namespace loquat {
class Aead {
 public:
  Aead(const std::string& name) : _name(name) {}
  std::optional<std::string> encrypt(const std::string& plain,
                                     const std::string& associated_data) const;
  std::optional<std::string> decrypt(const std::string& cipher,
                                     const std::string& associated_data) const;

 private:
  std::string _name;
};
}  // namespace loquat
