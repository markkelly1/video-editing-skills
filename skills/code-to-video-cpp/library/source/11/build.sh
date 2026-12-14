#!/usr/bin/env bash
set -e
cd "$(dirname "$0")"
mkdir -p scratch
TMPDIR="$PWD/scratch" clang++ -std=c++20 -O3 -ffp-contract=fast render.cpp -o render
