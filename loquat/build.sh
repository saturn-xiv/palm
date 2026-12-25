#!/bin/bash

set -e

. /etc/os-release

export VCPKG_DISABLE_METRICS=1
export VCPKG_DEFAULT_BINARY_CACHE=$PWD/.cache
mkdir -p $VCPKG_DEFAULT_BINARY_CACHE

function build_project() {
  cmake --preset=$1
  cmake --build build/$1
}

build_project $(uname -m)

# cmake -DCMAKE_BUILD_TYPE=Release \
#     -DABSL_PROPAGATE_CXX_STD=ON \
#     -DTINK_BUILD_TESTONLY=OFF -DTINK_BUILD_TESTS=OFF \
#     -B $BUILD_ROOT -S $SOURCE_ROOT
# make -C $BUILD_ROOT loquat

echo 'done.'
exit 0
