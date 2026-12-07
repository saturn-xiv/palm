#!/bin/bash

set -e

declare -a cpp_projects=("camellia" "chrysanthemum")
for p in "${cpp_projects[@]}"
do
    clang-format -i $p/include/$p/*.hpp $p/src/*.cpp
done

clang-format -i tests/*.cpp

exit 0
