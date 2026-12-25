#!/bin/bash

set -e

export PROTOBUF_VERSION="37.1"
export GRPC_VERSION="1.86.1"
export RUST_PLUGIN_VERSION="0.9.0"

function by_packages() {
  local PROTOBUF_HOME=$HOME/local/protobuf

  if [ ! -f $HOME/downloads/protoc-${PROTOBUF_VERSION}-linux-x86_64.zip ]
  then
      wget -P $HOME/downloads https://github.com/protocolbuffers/protobuf/releases/download/v${PROTOBUF_VERSION}/protoc-${PROTOBUF_VERSION}-linux-x86_64.zip
  fi

  if [ ! -f $HOME/downloads/protoc-gen-rust-grpc-${RUST_PLUGIN_VERSION}-linux-x86_64.zip ]
  then
      wget -P $HOME/downloads https://github.com/grpc/grpc-rust/releases/download/protoc-gen-rust-grpc-v${RUST_PLUGIN_VERSION}/protoc-gen-rust-grpc-${RUST_PLUGIN_VERSION}-linux-x86_64.zip
  fi

  if [ -d $PROTOBUF_HOME ]
  then
      echo "folder $PROTOBUF_HOME already exists."
      exit 1
  fi

  mkdir -p $PROTOBUF_HOME
  unzip $HOME/downloads/protoc-${PROTOBUF_VERSION}-linux-x86_64.zip -d $PROTOBUF_HOME
  unzip $HOME/downloads/protoc-gen-rust-grpc-${RUST_PLUGIN_VERSION}-linux-x86_64.zip -d $PROTOBUF_HOME

  echo "done(protoc-${PROTOBUF_VERSION}, rust-($RUST_PLUGIN_VERSION))."
}

function by_sources() {
  local source_dir=$HOME/downloads/grpc
  local build_dir=$HOME/build/grpc
  local target_dir=$HOME/.local

  if [[ -d $build_dir ]]
  then
    rm -r $build_dir
  fi

  if [[ ! -d $source_dir ]]
  then
    git clone -b v$GRPC_VERSION https://github.com/grpc/grpc.git $source_dir
  fi
  cd $source_dir/
  git checkout -f
  git checkout master
  git pull
  git checkout v${GRPC_VERSION}
  git submodule update --init --recursive
  cd $source_dir/third_party/protobuf/
  git checkout v${PROTOBUF_VERSION}
  git submodule update --init --recursive
  cmake -DCMAKE_CXX_STANDARD=17 -DCMAKE_CXX_STANDARD_REQUIRED=ON -DCMAKE_BUILD_TYPE=Release -G Ninja \
    -DgRPC_INSTALL=ON -DgRPC_BUILD_TESTS=OFF \
    -DCMAKE_INSTALL_PREFIX=$target_dir -B $build_dir -S $source_dir
  cmake --build $build_dir
  cmake --install $build_dir
}

by_sources

exit 0
