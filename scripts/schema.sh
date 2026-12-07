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

if [[ ! -f $VCPKG_PACKAGES_HOME/cppgraphqlgen_x64-linux-release/tools/cppgraphqlgen/schemagen ]]
then
  echo "Couldn't found schemagen command"
  exit 1
fi

export BOUGAINVILLEA_INCLUDE_DIR=$WORK_DIR/bougainvillea/include
export BOUGAINVILLEA_SRC_DIR=$WORK_DIR/bougainvillea/src

if [[ -d $BOUGAINVILLEA_INCLUDE_DIR ]]
then
    rm -r $BOUGAINVILLEA_INCLUDE_DIR
fi
mkdir -p $BOUGAINVILLEA_INCLUDE_DIR

if [[ -d $BOUGAINVILLEA_SRC_DIR ]]
then
    rm -r $BOUGAINVILLEA_SRC_DIR
fi
mkdir -p $BOUGAINVILLEA_SRC_DIR

$VCPKG_PACKAGES_HOME/flatbuffers_x64-linux/tools/flatbuffers/flatc -o $BOUGAINVILLEA_SRC_DIR --cpp $WORK_DIR/protocols/*.fbs
mv $BOUGAINVILLEA_SRC_DIR/*_generated.h $BOUGAINVILLEA_INCLUDE_DIR/

$VCPKG_PACKAGES_HOME/protobuf_x64-linux-release/tools/protobuf/protoc \
    --plugin=protoc-gen-grpc=$VCPKG_PACKAGES_HOME/grpc_x64-linux/tools/grpc/grpc_cpp_plugin \
    -I $VCPKG_PACKAGES_HOME/protobuf_x64-linux-release/include/google/protobuf \
    -I $WORK_DIR/protocols \
    --cpp_out=$BOUGAINVILLEA_SRC_DIR --grpc_out=$BOUGAINVILLEA_SRC_DIR \
    $WORK_DIR/protocols/*.proto
mv $BOUGAINVILLEA_SRC_DIR/*.pb.h $BOUGAINVILLEA_INCLUDE_DIR/

$VCPKG_PACKAGES_HOME/cppgraphqlgen_x64-linux-release/tools/cppgraphqlgen/schemagen \
  -n "palm::chrysanthemum::v1" -p "chrysanthemum" \
  --source-dir $BOUGAINVILLEA_SRC_DIR --header-dir $BOUGAINVILLEA_INCLUDE_DIR \
  -s $WORK_DIR/protocols/schema.graphqls

exit 0
