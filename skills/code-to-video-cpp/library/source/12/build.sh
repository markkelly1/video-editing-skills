#!/bin/bash
set -eu
cd "$(dirname "$0")"
mkdir -p scratch
TMPDIR="$PWD/scratch" clang++ -O3 -std=c++20 -ffp-contract=fast -fno-math-errno main.cpp -o render
