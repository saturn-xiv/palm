#pragma once

#include <optional>
#include <string>

namespace loquat {
class Mac {
 public:
  Mac(const std::string& name) : _name(name) {}
  std::optional<std::string> compute(const std::string& plain) const;
  bool verify(const std::string& code, const std::string& plain) const;

 private:
  std::string _name;
};
}  // namespace loquat
