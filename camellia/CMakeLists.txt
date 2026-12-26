file(GLOB HEADER_LIST
  CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
)
file(GLOB SOURCE_LIST CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_library(camellia STATIC ${SOURCE_LIST})

find_package(Boost CONFIG REQUIRED COMPONENTS
  exception algorithm json property_tree url uuid hash2
)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(inja CONFIG REQUIRED)
find_package(OpenSSL REQUIRED)
find_package(unofficial-sodium CONFIG REQUIRED)
find_package(unofficial-argon2 CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)
find_package(httplib CONFIG REQUIRED)
find_package(cpr CONFIG REQUIRED)
find_package(libpqxx CONFIG REQUIRED)
find_package(rabbitmq-c CONFIG REQUIRED)
find_package(pugixml CONFIG REQUIRED)
find_package(redis++ CONFIG REQUIRED)
find_package(tomlplusplus CONFIG REQUIRED)
find_package(yaml-cpp CONFIG REQUIRED)

find_path(CPPCODEC_INCLUDE_DIRS "cppcodec/base32_crockford.hpp")

# --------------------------------------------------------

set(_saved_cxx_standard ${CMAKE_CXX_STANDARD})
set(CMAKE_CXX_STANDARD 17)
# https://github.com/tink-crypto/tink-cc
FetchContent_Declare(tink
  GIT_REPOSITORY  "https://github.com/tink-crypto/tink-cc.git"
  GIT_TAG         "v3.0.0"
)
FetchContent_MakeAvailable(tink)
set(CMAKE_CXX_STANDARD ${_saved_cxx_standard})

# --------------------------------------------------------
# set_target_properties(camellia PROPERTIES CXX_VISIBILITY_PRESET hidden)
# target_compile_features(camellia PRIVATE cxx_std_23)
target_link_libraries(camellia PUBLIC bougainvillea
  Boost::exception Boost::property_tree
  Boost::algorithm Boost::json Boost::hash2
  Boost::url Boost::uuid
  pantor::inja nlohmann_json::nlohmann_json
  pugixml::static pugixml::pugixml tomlplusplus::tomlplusplus yaml-cpp::yaml-cpp
  spdlog::spdlog_header_only
  libpqxx::pqxx redis++::redis++_static rabbitmq::rabbitmq-static
  cpr::cpr
  OpenSSL::SSL OpenSSL::Crypto
  unofficial-sodium::sodium
  unofficial::argon2::libargon2
  tink::tink
)

target_include_directories(camellia PUBLIC
  ${CPPCODEC_INCLUDE_DIRS}

  ${PROJECT_SOURCE_DIR}/include
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

source_group(
  TREE "${CMAKE_CURRENT_SOURCE_DIR}/include"
  PREFIX "Header Files"
  FILES ${HEADER_LIST}
)
