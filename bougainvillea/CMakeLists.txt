file(GLOB HEADER_LIST
  CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/include/*.h"
)
file(GLOB CC_SOURCE_LIST
  CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cc"
)
file(GLOB CPP_SOURCE_LIST
  CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

add_library(bougainvillea STATIC ${CC_SOURCE_LIST} ${CPP_SOURCE_LIST})

find_package(gRPC CONFIG REQUIRED)
find_package(cppgraphqlgen CONFIG REQUIRED)
find_package(flatbuffers CONFIG REQUIRED)

target_link_libraries(bougainvillea PUBLIC
  flatbuffers::flatbuffers
  gRPC::gpr gRPC::grpc gRPC::grpc++ gRPC::grpc++_alts gRPC::grpc++_reflection
  cppgraphqlgen::graphqlpeg cppgraphqlgen::graphqlcoro cppgraphqlgen::graphqlservice
  cppgraphqlgen::graphqljson cppgraphqlgen::graphqlclient
)

target_include_directories(bougainvillea PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

source_group(
  TREE "${CMAKE_CURRENT_SOURCE_DIR}/include"
  PREFIX "Header Files"
  FILES ${HEADER_LIST}
)
