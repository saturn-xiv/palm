cmake_minimum_required(VERSION 3.22)
include(FetchContent)

project(
    palm
    VERSION 2026.12.21
    DESCRIPTION "An open-source online education solution."
    LANGUAGES C CXX)
# --------------------------------------------------------
set(CMAKE_CXX_STANDARD 23)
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
add_subdirectory(bougainvillea)
add_subdirectory(loquat)
# add_subdirectory(camellia)
# add_subdirectory(chrysanthemum)
# add_subdirectory(tests)
