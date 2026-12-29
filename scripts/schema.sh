#!/bin/bash

set -e

export WORK_DIR=$PWD
export VCPKG_PACKAGES_HOME=$PWD/vcpkg/packages
export PYTHON_HOME=$(python3 -c "import sys; import os; print(os.path.dirname(os.path.dirname(sys.executable)))")
export NODE_BIN=$(command -v node)

if [[ ! -f $VCPKG_PACKAGES_HOME/flatbuffers_x64-linux/tools/flatbuffers/flatc ]]
then
  echo "Couldn't found flatc command"
  exit 1
fi

if [[ ! -f $VCPKG_PACKAGES_HOME/protobuf_x64-linux-release/tools/protobuf/protoc ]]
then
  echo "Couldn't found protoc command"
  exit 1
fi

if [[ ! -f $PYTHON_HOME/bin/python-grpc-tools-protoc ]]
then
  echo "Couldn't found protoc plugin for Python: pip install 'grpcio-tools~=1.86'"
  exit 1
fi

# if [[ ! -f $(dirname $NODE_BIN)/protoc-gen-js || ! -f $(dirname $NODE_BIN)/protoc-gen-grpc-web ]]
if ! command -v protoc-gen-js >/dev/null 2>&1 || ! command -v protoc-gen-grpc-web >/dev/null 2>&1
then
	echo "Couldn't found protoc plugin for TypeScript, please check: https://github.com/grpc/grpc-web#code-generator-plugins"
  exit 1
fi

function generate_bougainvillea() {
  echo "generate bougainvillea..."
  local BOUGAINVILLEA_INCLUDE_DIR=$WORK_DIR/bougainvillea/include
  local BOUGAINVILLEA_SRC_DIR=$WORK_DIR/bougainvillea/src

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
}

function generate_chrysanthemum_dashboard() {
  echo "generate chrysanthemum dashboard..."
  local target=$WORK_DIR/chrysanthemum/dashboard-webpack/src/protocols
  if [ -d $target ]
  then
      rm -r $target
  fi
  mkdir -p $target

  $VCPKG_PACKAGES_HOME/protobuf_x64-linux-release/tools/protobuf/protoc \
    -I $VCPKG_PACKAGES_HOME/protobuf_x64-linux-release/include/google/protobuf \
    -I $WORK_DIR/protocols \
    --js_out=import_style=commonjs,binary:$target \
    --grpc-web_out=import_style=typescript,mode=grpcweb:$target \
    $WORK_DIR/protocols/*.proto
}

function generate_hyacinth() {
  echo "generate hyacinth protocols..."
  cd $WORK_DIR/hyacinth/src/
  rm -f hyacinth/protocols/*_pb2*
  PYTHON_GIL=0 python3 -m grpc_tools.protoc \
    -Ihyacinth/protocols=$WORK_DIR/protocols -I $VCPKG_PACKAGES_HOME/protobuf_x64-linux-release/include/google/protobuf \
    --python_out=. --pyi_out=. --grpc_python_out=. \
    $WORK_DIR/protocols/hydrangea.proto $WORK_DIR/protocols/dahlia.proto $WORK_DIR/protocols/portal.proto
}

generate_hyacinth
generate_bougainvillea
generate_chrysanthemum_dashboard

echo 'done.'
exit 0
