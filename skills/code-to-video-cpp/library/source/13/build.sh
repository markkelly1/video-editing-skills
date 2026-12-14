#!/bin/sh
set -eu
mkdir -p scratch
TMPDIR="$PWD/scratch" clang++ -std=c++20 -O3 -ffp-contract=fast -Wall -Wextra main.cpp -o render
