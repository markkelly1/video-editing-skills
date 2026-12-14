#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p scratch
objects=()
for source in ./*.cpp; do
    obj=scratch/$(basename "$source" .cpp).o
    rebuild=0
    for path in "$source" build.sh palette.hpp actor.hpp tailor.hpp sala.hpp $(awk -F'"' '/^#include "/ {print $2}' "$source"); do
        if [[ ! -f "$obj" || "$path" -nt "$obj" ]]; then rebuild=1; fi
    done
    if [[ $rebuild == 1 ]]; then
        clang++ -std=c++20 -O3 -ffast-math -fno-math-errno -c "$source" -o "$obj"
    fi
    objects+=("$obj")
done
clang++ -std=c++20 -O3 "${objects[@]}" -o "scratch/renderer-$$"
mv "scratch/renderer-$$" render
