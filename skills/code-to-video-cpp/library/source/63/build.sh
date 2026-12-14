#!/bin/bash
set -eu
cd "$(dirname "$0")"
mkdir -p scratch
clang++ -O3 -std=c++20 -ffast-math -fno-math-errno main.cpp -o scratch/new
mv scratch/new render
