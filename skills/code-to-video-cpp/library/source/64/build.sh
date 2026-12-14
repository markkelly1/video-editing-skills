#!/bin/bash
set -eu
cd "$(dirname "$0")"
mkdir -p scratch
for f in *.cpp; do
    o=scratch/${f%.cpp}.o
    force=0
    for h in *.hpp; do
        [[ "$h" -nt "$o" ]] && force=1
    done
    if [[ ! -f "$o" || "$f" -nt "$o" || "$force" = 1 ]]; then
        clang++ -O3 -std=c++20 -ffast-math -fno-math-errno -c "$f" -o "$o"
    fi
done
clang++ scratch/*.o -o scratch/new
mv scratch/new render
