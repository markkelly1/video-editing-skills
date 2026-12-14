#!/bin/sh
set -eu
cd "$(dirname "$0")"
clang++ -std=c++20 -O3 -ffp-contract=fast -fno-math-errno main.cpp -o render
