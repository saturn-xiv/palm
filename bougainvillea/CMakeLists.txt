file(GLOB HEADER_LIST
  CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/include/*.h"
)
file(GLOB SOURCE_LIST CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cc")

add_library(bougainvillea STATIC ${SOURCE_LIST})

target_link_libraries(bougainvillea PUBLIC
  gRPC::gpr gRPC::grpc gRPC::grpc++ gRPC::grpc++_alts
)

target_include_directories(bougainvillea PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

source_group(
  TREE "${CMAKE_CURRENT_SOURCE_DIR}/include"
  PREFIX "Header Files"
  FILES ${HEADER_LIST}
)
