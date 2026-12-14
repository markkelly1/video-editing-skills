#!/bin/bash
set -eu
cd "$(dirname "$0")"
mkdir -p scratch
TMPDIR="$PWD/scratch" clang++ -std=c++20 -O3 -ffast-math -fno-math-errno -Wall -Wextra -Wno-unused-parameter main.cpp -o render
