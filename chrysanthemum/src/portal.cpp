#include "chrysanthemum/portal.hpp"
#include "palm/version.hpp"

#include <format>

std::string chrysanthemum::version() {
  const std::string it =
      std::format("{}({})", palm::GIT_VERSION, palm::BUILD_TIME);
  return it;
}
