#!/bin/sh
set -eu
cd "$(dirname "$0")"
mkdir -p scratch
TMPDIR="$PWD/scratch/" clang++ -std=c++20 -O3 -ffast-math main.cpp -o scratch/render
mv scratch/render ./render
