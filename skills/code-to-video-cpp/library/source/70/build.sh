#!/bin/bash
set -eu
cd "$(dirname "$0")"
mkdir -p scratch
clang++ -O3 -std=c++20 -fno-math-errno -ffp-contract=fast main.cpp -o render
