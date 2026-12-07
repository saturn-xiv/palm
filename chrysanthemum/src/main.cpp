#include "cstdlib"

#include "chrysanthemum/application.hpp"

#include <boost/exception/diagnostic_information.hpp>

int main(int argc, char** argv) {
  cactus::Application app;
  try {
    app.launch(argc, argv);
    return EXIT_SUCCESS;
  } catch (const std::exception& ex) {
    spdlog::error("{}", ex.what());
  } catch (...) {
    spdlog::error(boost::current_exception_diagnostic_information());
  }
  return EXIT_FAILURE;
}
