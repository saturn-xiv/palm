include("${VCPKG_ROOT_DIR}/triplets/community/arm64-linux-release.cmake")

set(VCPKG_CHAINLOAD_TOOLCHAIN_FILE
  "${CMAKE_CURRENT_LIST_DIR}/../toolchains/llvm/aarch64.cmake"
)
