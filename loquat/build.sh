#!/bin/bash

set -e

source /etc/os-release

function build_project() {
  # xmake f -y -m release -c -p cross -a $1 --cross=$1-linux-gnu-
  # xmake

  cmake -DCMAKE_BUILD_TYPE=Release -G Ninja \
    -DABSL_PROPAGATE_CXX_STD=ON \
    -Dprotobuf_BUILD_TESTS=OFF \
    -DTINK_USE_INSTALLED_ABSEIL=ON -DTINK_USE_INSTALLED_PROTOBUF=ON -DTINK_BUILD_TESTS=OFF \
    -Dprotobuf_BUILD_PROTOC_BINARIES=OFF -DProtobuf_PROTOC_EXECUTABLE=$PWD/protoc-37.1/bin/protoc \
    -DgRPC_BUILD_GRPC_PYTHON_PLUGIN=OFF -DgRPC_ABSL_PROVIDER=package -DgRPC_PROTOBUF_PROVIDER=package -DgRPC_BUILD_TESTS=OFF \
    --toolchain $(dirname -- "$PWD")/toolchains/clang/$1.cmake \
    -B build/$1 -S .
  cmake --build build/$1
}

if [[ "$ID" == "ubuntu" || "$ID" == "debian" ]]
then
  targets=("x86_64" "aarch64" "riscv64")
  for t in "${targets[@]}"
  do
    build_project $t
  done
else
  build_project $(uname -m)
fi

exit 0
