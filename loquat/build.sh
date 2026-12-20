#!/bin/bash

set -e

targets=("x86_64" "aarch64" "riscv64")
for t in "${targets[@]}"
do
  xmake f -m release -c -p cross -a $t --cross=$t-linux-gnu-
  xmake
done

exit 0
