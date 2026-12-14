#!/bin/bash
set -eu
cd "$(dirname "$0")"
clang++ -std=c++20 -O3 -ffast-math -ffp-contract=fast -DNDEBUG main.cpp -o render
