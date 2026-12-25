cmake_minimum_required(VERSION 3.28)
project(palm VERSION 2026.12.25 LANGUAGES CXX)

# --------------------------------------------------------
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# --------------------------------------------------------
file(GLOB HEADER_LIST
  CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
)
file(GLOB SOURCE_LIST
  CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)
# --------------------------------------------------------
if(CMAKE_CROSSCOMPILING)
  if(NOT TARGET protobuf::protoc)
    add_executable(protobuf::protoc IMPORTED)
    set_target_properties(protobuf::protoc PROPERTIES
    IMPORTED_LOCATION "${Protobuf_PROTOC_EXECUTABLE}"
  )
  endif()
endif()

include(FetchContent)
set(FETCHCONTENT_QUIET OFF)
# --------------------------------------------------------
# https://github.com/abseil/abseil-cpp
FetchContent_Declare(absl
  GIT_REPOSITORY "https://github.com/abseil/abseil-cpp.git"
  GIT_TAG        "20260817.0"
  OVERRIDE_FIND_PACKAGE
)
# https://github.com/protocolbuffers/protobuf
FetchContent_Declare(Protobuf
  GIT_REPOSITORY "https://github.com/protocolbuffers/protobuf.git"
  GIT_TAG        "v37.1"
  OVERRIDE_FIND_PACKAGE
)
FetchContent_MakeAvailable(absl Protobuf)

# https://grpc.io/blog/cmake-improvements/
# https://github.com/grpc/grpc
FetchContent_Declare(gRPC
  GIT_REPOSITORY "https://github.com/grpc/grpc.git"
  GIT_TAG        "v1.86.1"
)

# https://developers.google.com/tink/setup/cc
# https://github.com/tink-crypto/tink-cc
FetchContent_Declare(tink
  GIT_REPOSITORY  "https://github.com/tink-crypto/tink-cc.git"
  GIT_TAG         "v3.0.0"
)
# https://github.com/protocolbuffers/protobuf/releases/tag/v36.2
# https://github.com/gabime/spdlog
FetchContent_Declare(spdlog
  GIT_REPOSITORY  "https://github.com/gabime/spdlog.git"
  GIT_TAG         "v1.17.0"
)

FetchContent_MakeAvailable(spdlog gRPC tink)
# --------------------------------------------------------
add_library(loquat SHARED ${SOURCE_LIST})

target_link_libraries(loquat PRIVATE
  spdlog::spdlog_header_only tink::tink
)

target_include_directories(loquat PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

source_group(
  TREE "${CMAKE_CURRENT_SOURCE_DIR}/include"
  PREFIX "Header Files"
  FILES ${HEADER_LIST}
)
