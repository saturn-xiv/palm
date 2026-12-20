#!/bin/bash

set -e

export WORK_DIR=$PWD

declare -a cpp_projects=("loquat" "camellia" "chrysanthemum")
for p in "${cpp_projects[@]}"
do
    clang-format -i $WORK_DIR/$p/include/$p/*.hpp $WORK_DIR/$p/src/*.cpp
done

clang-format -i $WORK_DIR/tests/*.cpp

cd $WORK_DIR/hyacinth/
autopep8 --in-place --recursive src --exclude="src/hyacinth/protocols/*"

exit 0
