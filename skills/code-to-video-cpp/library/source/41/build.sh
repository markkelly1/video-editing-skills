#!/bin/bash
set -eu
mkdir -p scratch
TMPDIR="$PWD/scratch" clang++ -std=c++20 -O3 -ffast-math -Wall -Wextra -Wno-unused-parameter studio.cpp -o scratch/master && mv scratch/master render
