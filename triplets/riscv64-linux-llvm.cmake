include("${VCPKG_ROOT_DIR}/triplets/community/riscv64-linux-release.cmake")

set(VCPKG_CHAINLOAD_TOOLCHAIN_FILE
  "${CMAKE_CURRENT_LIST_DIR}/../toolchains/llvm/riscv64.cmake"
)
