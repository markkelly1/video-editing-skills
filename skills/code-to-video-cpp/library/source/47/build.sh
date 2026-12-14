#!/bin/sh
set -eu
cd "$(dirname "$0")"
clang++ -std=c++20 -O3 -ffast-math -fno-math-errno run.cpp -o scratch/loom
mv scratch/loom render
