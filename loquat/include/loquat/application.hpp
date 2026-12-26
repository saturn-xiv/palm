#pragma once

namespace loquat {
class Application {
 public:
  Application() {}
  int launch(int argc, char** argv) const;
};
}  // namespace loquat
