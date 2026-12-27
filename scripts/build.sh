#!/bin/bash

set -e

source /etc/os-release

export WORK_DIR=$PWD
export PACKAGE_NAME=palm_"$(git describe --tags --always --dirty)+${VERSION_CODENAME}"
export TARGET_DIR=$WORK_DIR/tmp

export VCPKG_DISABLE_METRICS=1
export VCPKG_DEFAULT_BINARY_CACHE=$PWD/.cache
mkdir -p $VCPKG_DEFAULT_BINARY_CACHE

# -----------------------------------------------------------------------------

function build_python3() {
  local python_home=$WORK_DIR/tmp/python
  if [ ! -d $python_home ]
  then
      python3 -m venv $python_home
  fi
  source $python_home/bin/activate
  pip install build

  cd $WORK_DIR/$1/
  if [ -d dist ]
  then
      rm -r dist
  fi
  python3 -m build
  deactivate
}

# https://github.com/tink-crypto/tink-cc/blob/main/cmake/TinkWorkspace.cmake
function build_cpp() {
  # -DTINK_CXX_STANDARD=17 -DTINK_USE_INSTALLED_ABSEIL=ON -DTINK_USE_INSTALLED_PROTOBUF=ON -DTINK_USE_SYSTEM_OPENSSL=ON -DTINK_BUILD_TESTS=OFF
  cmake --preset=$1
  cmake --build build/$1
}

function build_dashboard() {
  cd $WORK_DIR/${1}/dashboard-webpack/

  if [[ ! -d node_modules ]]
  then
      npm install --silent
  fi
  npm run build
}

function build_maven() {
  cd $WORK_DIR/$1/
  mvn clean package
}

function build_deb() {
  local package=${PACKAGE_NAME}_$1
  local target_dir=${TARGET_DIR}/${package}
  echo "building $package.deb"

  cd $WORK_DIR/chrysanthemum/
  mkdir -p ${target_dir}/etc/palm/chrysanthemum
  cp staging.toml ${target_dir}/etc/palm/chrysanthemum/config.toml
  cp db/staging.properties ${target_dir}/etc/palm/chrysanthemum/liquibase.properties
  mkdir -p ${target_dir}/usr/share/palm/chrysanthemum
  cp -r dashboard-webpack/dist ${target_dir}/usr/share/palm/chrysanthemum/dashboard
  cp -r assets locales README.md ${target_dir}/usr/share/palm/chrysanthemum/
  mkdir -p ${target_dir}/usr/share/palm/chrysanthemum/db
  cd db/
  cp -r change-logs README.md ${target_dir}/usr/share/palm/chrysanthemum/db/

  cd $WORK_DIR/marigold/
  cp target/marigold-*.jar ${target_dir}/usr/share/palm/
  mkdir -p ${target_dir}/etc/palm/marigold
  cp logback.xml README.md ${target_dir}/etc/palm/marigold/
  cp staging.properties ${target_dir}/etc/palm/marigold/config.properties

  cd $WORK_DIR/hyacinth/
  cp dist/hyacinth-*-py3-none-any.whl ${target_dir}/user/share/palm
  mkdir -p ${target_dir}/etc/palm/hyacinth/
  cp README.md ${target_dir}/etc/palm/hyacinth/
  cp staging.toml ${target_dir}/etc/palm/hyacinth/config.toml

  cat <<EOF >${target_dir}/etc/palm/chrysanthemum/config.toml
[http]
cookie-key="openssl rand -base64 64"

[postgresql]

[redis]

[sedweedfs]

[smtp]

EOF

  mkdir -p ${target_dir}/DEBIAN
  cat <<EOF > ${target_dir}/DEBIAN/control
Package: palm
Version: $(date +"%Y.%-m.%-d")-$(git rev-parse --short HEAD)
Architecture: ${1}
Maintainer: "$(git log -1 --pretty=format:'%an') <$(git log -1 --pretty=format:'%ae')">
Depends: python3 (>= 3.14)
Section: net
Priority: optional
Description: An open-source online education solution
    This package need jvm & python3 runtime.
EOF

  cd ${TARGET_DIR}/
  dpkg-deb --root-owner-group --build $package ${package}.deb
  md5sum ${package}.deb > ${package}.md5
  rm -r $package
}

function build_maven() {
  cd $WORK_DIR/$1/
  mvn clean
  mvn package -Dmaven.test.skip=true
}

# -----------------------------------------------------------------------------

cd $WORK_DIR/chrysanthemum/
if [[ ! -d node_modules ]]
then
    npm install --silent
fi

build_maven marigold
build_python3 hyacinth
build_dashboard chrysanthemum

cd $WORK_DIR/
case "$ID" in
  ubuntu|debian)
    declare -a targets=("x86_64" "aarch64" "riscv64")
    for i in "${targets[@]}"
    do
      build_cpp $i
    done

    mkdir -p ${TARGET_DIR}/${PACKAGE_NAME}_amd64/usr/bin
    cp $WORK_DIR/build/x86_64/chrysanthemum/chrysanthemum ${TARGET_DIR}/${PACKAGE_NAME}_amd64/usr/bin/
    build_deb amd64

    mkdir -p ${TARGET_DIR}/${PACKAGE_NAME}_arm64/usr/bin
    cp $WORK_DIR/build/aarch64/chrysanthemum/chrysanthemum ${TARGET_DIR}/${PACKAGE_NAME}_arm64/usr/bin/
    build_deb arm64

    mkdir -p ${TARGET_DIR}/${PACKAGE_NAME}_riscv64/usr/bin
    cp $WORK_DIR/build/riscv64/chrysanthemum/chrysanthemum ${TARGET_DIR}/${PACKAGE_NAME}_riscv64/usr/bin/
    build_deb riscv64
    ;;
  arch)
    export CC=/usr/bin/clang
    export CXX=/usr/bin/clang++
    build_cpp $(uname -m)
    ;;
  *)
    echo "Unsupported: $PRETTY_NAME"
    exit 1
    ;;
esac

echo "done."
exit 0
