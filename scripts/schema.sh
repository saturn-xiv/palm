#!/bin/bash

set -e

export WORK_DIR=$PWD
export VCPKG_PACKAGES_HOME=$PWD/vcpkg/packages
export PYTHON_HOME=$(python3 -c "import sys; import os; print(os.path.dirname(os.path.dirname(sys.executable)))")
export NODE_BIN=$(command -v node)

if [[ ! -f $VCPKG_PACKAGES_HOME/flatbuffers_x64-linux/tools/flatbuffers/flatc ]]
then
  echo "Couldn't found flatc command"
fi

if [[ ! -f $VCPKG_PACKAGES_HOME/protobuf_x64-linux-release/tools/protobuf/protoc ]]
then
    echo "Couldn't found protoc command"
    exit 1
fi

if [[ ! -f $VCPKG_PACKAGES_HOME/packages/cppgraphqlgen_x64-linux-release/tools/cppgraphqlgen/schemagen ]]
then
  echo "Couldn't found schemagen command"
  exit 1
fi

if [[ -d $WORK_DIR/bougainvillea/include ]]
then
    rm -r $WORK_DIR/bougainvillea/include
fi

if [[ -d $WORK_DIR/bougainvillea/src ]]
then
    rm -r $WORK_DIR/bougainvillea/src
fi

$VCPKG_PACKAGES_HOME/flatbuffers_x64-linux/tools/flatbuffers/flatc -o $WORK_DIR/bougainvillea/src --cpp $WORK_DIR/protocols/*.fbs

$VCPKG_PACKAGES_HOME/protobuf_x64-linux-release/tools/protobuf/protoc \
    --plugin=protoc-gen-grpc=$VCPKG_PACKAGES_HOME/grpc_x64-linux/tools/grpc/grpc_cpp_plugin \
    -I $VCPKG_PACKAGES_HOME/protobuf_x64-linux-release/include/google/protobuf \
    -I $WORK_DIR/protocols \
    --cpp_out=$WORK_DIR/bougainvillea/src --grpc_out=$WORK_DIR/bougainvillea/src \
    $WORK_DIR/protocols/*.proto

$VCPKG_PACKAGES_HOME/packages/cppgraphqlgen_x64-linux-release/tools/cppgraphqlgen/schemagen \
  -n "palm::chrysanthemum::v1" -p "chrysanthemum" \
  --source-dir $WORK_DIR/bougainvillea/src --header-dir $WORK_DIR/bougainvillea/include \
  -s $WORK_DIR/protocols/schema.graphqls

exit 0
