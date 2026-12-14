#!/bin/bash
set -eo pipefail
cd "$(dirname "$0")"
mkdir -p scratch
clang++ -std=c++20 -O3 -ffp-contract=fast -fno-math-errno -Wno-c++11-narrowing main.cpp -o scratch/new-render
mv scratch/new-render render
