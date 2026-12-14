#!/bin/sh
set -eu
cd "$(dirname "$0")"
clang++ -std=c++20 -O3 -fno-math-errno -ffp-contract=fast main.cpp -o scratch/program
mv scratch/program render
