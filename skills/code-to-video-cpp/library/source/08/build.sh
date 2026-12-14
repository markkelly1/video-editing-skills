#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p scratch
TMPDIR="$PWD/scratch" clang++ -std=c++20 -O3 -ffp-contract=fast frames.cpp -o render
