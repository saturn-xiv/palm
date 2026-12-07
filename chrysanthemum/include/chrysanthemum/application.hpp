#pragma once

#include <cstdint>
#include <string>

namespace chrysanthemum {
class Application {
 public:
  void launch(int argc, char** argv) const;

 private:
  void http(const std::string& config_file, uint16_t port);
};
}  // namespace chrysanthemum
