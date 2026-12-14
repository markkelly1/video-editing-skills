#!/bin/bash
set -eu
cd "$(dirname "$0")"
mkdir -p scratch
clang++ -std=c++20 -O3 -ffast-math main.cpp -o scratch/print
mv scratch/print render
