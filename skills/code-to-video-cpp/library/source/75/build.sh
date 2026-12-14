#!/bin/bash
set -eu
cd "$(dirname "$0")"
mkdir -p scratch
TMPDIR="$PWD/scratch" clang++ -std=c++20 -O3 -fno-math-errno -ffp-contract=fast -Wall -Wextra main.cpp -o render
