include("${VCPKG_ROOT_DIR}/triplets/community/x64-linux-release.cmake")

set(VCPKG_CHAINLOAD_TOOLCHAIN_FILE
  "${CMAKE_CURRENT_LIST_DIR}/../toolchains/clang/x86_64.cmake"
)
