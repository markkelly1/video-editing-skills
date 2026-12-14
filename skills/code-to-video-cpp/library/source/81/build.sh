#!/bin/bash
set -eu
cd "$(dirname "$0")"
mkdir -p scratch
TMPDIR="$PWD/scratch" clang++ -std=c++20 -O3 -ffp-contract=fast -fno-math-errno main.cpp -o scratch/bin
mv -f scratch/bin render
