set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR x86_64)

if(NOT DEFINED ENV{LLVM_HOME})
  message(FATAL_ERROR "LLVM_HOME environment variable isn't set")
endif()

set(CMAKE_C_COMPILER "$ENV{LLVM_HOME}/bin/clang")
set(CMAKE_CXX_COMPILER "$ENV{LLVM_HOME}/bin/clang++")
set(CMAKE_ASM_COMPILER "$ENV{LLVM_HOME}/bin/clang")

string(APPEND CMAKE_EXE_LINKER_FLAGS_INIT " -fuse-ld=lld")
string(APPEND CMAKE_SHARED_LINKER_FLAGS_INIT " -fuse-ld=lld")
string(APPEND CMAKE_MODULE_LINKER_FLAGS_INIT " -fuse-ld=lld")
