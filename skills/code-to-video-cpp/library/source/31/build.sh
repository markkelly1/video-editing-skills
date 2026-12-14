#!/bin/bash
set -eu
cd "$(dirname "$0")"
clang++ -O3 -std=c++20 -ffast-math -fno-math-errno main.cpp -o render
