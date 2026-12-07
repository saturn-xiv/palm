cmake_minimum_required(VERSION 3.22)
include(FetchContent)

project(
    palm
    VERSION 2026.12.7
    DESCRIPTION "An open-source online education solution."
    LANGUAGES C CXX)
# --------------------------------------------------------
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
# --------------------------------------------------------
execute_process(COMMAND git describe --tags --always --dirty
    OUTPUT_VARIABLE GIT_REV
    ERROR_QUIET
)
string(STRIP "${GIT_REV}" GIT_REV)
string(TIMESTAMP BUILD_TIME UTC)
configure_file(
  include/palm/version.h.in ${PROJECT_SOURCE_DIR}/include/palm/version.hpp
)
# --------------------------------------------------------
find_package(argparse CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(inja CONFIG REQUIRED)
find_package(OpenSSL REQUIRED)
find_package(gRPC CONFIG REQUIRED)
find_package(unofficial-sodium CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)
find_package(Boost CONFIG REQUIRED COMPONENTS exception)
# --------------------------------------------------------
# https://github.com/tink-crypto/tink-cc
FetchContent_Declare(tink
  GIT_REPOSITORY  "https://github.com/tink-crypto/tink-cc.git"
  GIT_TAG         "v2.8.0"
)

FetchContent_MakeAvailable(tink)
# --------------------------------------------------------
add_subdirectory(bougainvillea)
add_subdirectory(camellia)
add_subdirectory(chrysanthemum)
add_subdirectory(tests)
