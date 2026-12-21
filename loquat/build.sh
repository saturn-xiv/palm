#!/bin/bash

set -e

targets=("x86_64" "aarch64" "riscv64")

for t in "${targets[@]}"
do
  # xmake f -y -m release -c -p cross -a $t --cross=$t-linux-gnu-
  # xmake

  cmake -DCMAKE_BUILD_TYPE=Release -G Ninja \
    -DTINK_CXX_STANDARD=17 -DTINK_BUILD_TESTS=OFF \
    -Dprotobuf_BUILD_PROTOC_BINARIES=OFF -DProtobuf_PROTOC_EXECUTABLE=$PWD/protoc-36.2/bin/protoc \
    --toolchain $(dirname -- "$PWD")/toolchains/clang/$t.cmake \
    -B build/$t -S .
  cmake --build build/$t
done

exit 0
