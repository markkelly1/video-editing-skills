#!/bin/bash
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d .build.XXXXXX)
trap 'rm -f "$tmp/render" && rmdir "$tmp"' EXIT
clang++ -std=c++20 -O3 -fno-math-errno -ffp-contract=fast main.cpp -o "$tmp/render"
mv -f "$tmp/render" render
