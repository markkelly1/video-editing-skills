#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")"
mkdir -p scratch
TMPDIR="$PWD/scratch" clang++ -std=c++20 -O3 -ffast-math -fno-math-errno -o render main.cpp
