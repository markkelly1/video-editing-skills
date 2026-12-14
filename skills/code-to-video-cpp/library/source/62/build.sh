#!/bin/bash
set -eu
cd "$(dirname "$0")"
mkdir -p scratch
clang++ -std=c++20 -O3 -ffast-math -fno-math-errno main.cpp -o scratch/negative
mv -f scratch/negative render
