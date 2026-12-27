#pragma once

#include <cstdint>

namespace loquat {
class Application {
 public:
  Application() {}
  int launch(int argc, char** argv) const;

 private:
  void rpc(uint16_t port) const;
};
}  // namespace loquat
