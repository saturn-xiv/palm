file(GLOB HEADER_LIST
  CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
)
file(GLOB SOURCE_LIST CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_library(camellia STATIC ${SOURCE_LIST})

target_link_libraries(camellia PUBLIC bougainvillea
  Boost::exception
  argparse::argparse
  pantor::inja nlohmann_json::nlohmann_json
  spdlog::spdlog_header_only
  OpenSSL::SSL OpenSSL::Crypto
  unofficial-sodium::sodium
  tink::static 
  tink::jwt::jwt_key_templates tink::jwt::jwt_mac tink::jwt::jwt_mac_config
)

target_include_directories(camellia PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

source_group(
  TREE "${CMAKE_CURRENT_SOURCE_DIR}/include"
  PREFIX "Header Files"
  FILES ${HEADER_LIST}
)
