#!/bin/bash
set -eu
cd "$(dirname "$0")"
mkdir -p scratch
clang++ -std=c++20 -O3 -ffp-contract=fast -fno-math-errno -Wall -Wextra main.cpp -o scratch/render-next
mv -f scratch/render-next render
