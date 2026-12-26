file(GLOB SOURCE_LIST CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_executable(chrysanthemum ${SOURCE_LIST})
# target_compile_features(chrysanthemum PRIVATE cxx_std_23)
set_target_properties(chrysanthemum PROPERTIES LINK_FLAGS_RELEASE -s)
target_link_options(chrysanthemum PRIVATE -static-libgcc -static-libstdc++)

find_package(argparse CONFIG REQUIRED)

target_link_libraries(chrysanthemum PRIVATE camellia
  argparse::argparse
)

target_include_directories(chrysanthemum PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)
