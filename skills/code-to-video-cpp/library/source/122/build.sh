#!/bin/bash
set -eu
cd "$(dirname "$0")"
mkdir -p scratch
clang++ -std=c++20 -O3 -fno-math-errno -ffp-contract=fast -Wall -Wextra main.cpp -o scratch/projector
mv scratch/projector render
