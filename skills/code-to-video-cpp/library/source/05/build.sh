#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
clang++ -std=c++20 -O3 -fno-math-errno -ffp-contract=fast main.cpp -o render
