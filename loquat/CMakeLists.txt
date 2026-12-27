file(GLOB HEADER_LIST
  CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
)
file(GLOB SOURCE_LIST CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_executable(loquat ${SOURCE_LIST})
set_target_properties(loquat PROPERTIES LINK_FLAGS_RELEASE -s)
target_link_options(loquat PRIVATE -static-libgcc -static-libstdc++)

find_package(Boost CONFIG REQUIRED COMPONENTS exception algorithm)
find_package(unofficial-sodium CONFIG REQUIRED)
find_package(unofficial-argon2 CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)
find_package(httplib CONFIG REQUIRED)
find_package(argparse CONFIG REQUIRED)


# --------------------------------------------------------
# https://github.com/tink-crypto/tink-cc
# https://developers.google.com/tink/setup/cc

#set(_saved_cxx_standard ${CMAKE_CXX_STANDARD})
#set(CMAKE_CXX_STANDARD 17)
FetchContent_Declare(tink
  GIT_REPOSITORY  "https://github.com/tink-crypto/tink-cc.git"
  GIT_TAG         "v3.0.0"
)
FetchContent_MakeAvailable(tink)
#set(CMAKE_CXX_STANDARD ${_saved_cxx_standard})

# --------------------------------------------------------
target_link_libraries(loquat PRIVATE bougainvillea
  argparse::argparse
  spdlog::spdlog_header_only
  Boost::exception Boost::algorithm
  unofficial-sodium::sodium
  unofficial::argon2::libargon2
  tink::tink
)

target_include_directories(loquat PUBLIC
  ${PROJECT_SOURCE_DIR}/include
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

source_group(
  TREE "${CMAKE_CURRENT_SOURCE_DIR}/include"
  PREFIX "Header Files"
  FILES ${HEADER_LIST}
)
