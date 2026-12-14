#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p scratch
export TMPDIR="$PWD/scratch"
clang++ -std=c++20 -O3 -ffast-math -fno-math-errno -Wall -Wextra main.cpp -o render
