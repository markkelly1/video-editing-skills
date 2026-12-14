#!/bin/bash
set -eu
cd "$(dirname "$0")"
mkdir -p scratch
clang++ -O3 -std=c++20 -ffast-math main.cpp -o scratch/studio && mv scratch/studio ./render
