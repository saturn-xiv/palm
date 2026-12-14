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

# https://github.com/tink-crypto/tink-cc/blob/main/cmake/TinkWorkspace.cmake
function build_cpp() {
  cmake -DTINK_CXX_STANDARD=17 -DTINK_USE_INSTALLED_ABSEIL=ON -DTINK_USE_INSTALLED_PROTOBUF=ON -DTINK_USE_SYSTEM_OPENSSL=ON -DTINK_BUILD_TESTS=OFF --preset=$1
  cmake --build build/$1
}

function build_dashboard() {
    cd $WORK_DIR/${1}/dashboard-webpack/

    if [[ ! -d node_modules ]]
    then
        npm install --silent
    fi
    npm run build -- --logLevel silent
}

function build_maven() {
  cd $WORK_DIR/$1/
  mvn clean package
}

function build_deb() {
    local package=${PACKAGE_NAME}_$1
    echo "building $package.deb"

    cd ${TARGET_DIR}/${package}/
    mkdir -p usr/share/palm/chrysanthemum
    cp -r $WORK_DIR/chrysanthemum/dashboard-webpack/dist usr/share/palm/chrysanthemum/dashboard

    cd $WORK_DIR/marigold/
    mkdir -p ${TARGET_DIR}/${package}/usr/share/palm/marigold
    cp application.properties logback.xml README.md ${TARGET_DIR}/${package}/usr/share/palm/marigold/

    mkdir -p etc/palm
    cat <<EOF >etc/palm/chrysanthemum.toml
[http]
cookie-key="openssl rand -base64 64"

[postgresql]

[redis]

[sedweedfs]

[smtp]

EOF

    mkdir -p DEBIAN
    cat <<EOF > DEBIAN/control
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

# -----------------------------------------------------------------------------

cd $WORK_DIR/chrysanthemum/
if [[ ! -d node_modules ]]
then
    npm install --silent
fi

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
    build_cpp x86_64
    ;;
  *)
    echo "Unsupported: $PRETTY_NAME"
    exit 1
    ;;
esac

echo "done."
exit 0
