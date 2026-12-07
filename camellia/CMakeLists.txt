file(GLOB HEADER_LIST
  CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
)
file(GLOB SOURCE_LIST CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_library(camellia STATIC ${SOURCE_LIST})

find_package(Boost CONFIG REQUIRED COMPONENTS
  exception algorithm json property_tree url uuid
)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(inja CONFIG REQUIRED)
find_package(OpenSSL REQUIRED)
find_package(unofficial-sodium CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)
find_package(httplib CONFIG REQUIRED)
find_package(cpr CONFIG REQUIRED)
find_package(cryptopp CONFIG REQUIRED)
find_package(libpqxx CONFIG REQUIRED)
find_package(rabbitmq-c CONFIG REQUIRED)
find_package(mailio CONFIG REQUIRED)
find_package(pugixml CONFIG REQUIRED)
find_package(redis++ CONFIG REQUIRED)
find_package(tomlplusplus CONFIG REQUIRED)
find_package(yaml-cpp CONFIG REQUIRED)

find_path(CPPCODEC_INCLUDE_DIRS "cppcodec/base32_crockford.hpp")

target_link_libraries(camellia PUBLIC bougainvillea
  Boost::exception Boost::algorithm Boost::json
  Boost::property_tree Boost::url Boost::uuid
  pantor::inja nlohmann_json::nlohmann_json
  pugixml::static pugixml::pugixml tomlplusplus::tomlplusplus yaml-cpp::yaml-cpp
  spdlog::spdlog_header_only
  libpqxx::pqxx redis++::redis++_static rabbitmq::rabbitmq-static
  mailio::mailio cpr::cpr
  OpenSSL::SSL OpenSSL::Crypto cryptopp::cryptopp unofficial-sodium::sodium
  tink::static
  tink::jwt::jwt_key_templates tink::jwt::jwt_mac tink::jwt::jwt_mac_config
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
