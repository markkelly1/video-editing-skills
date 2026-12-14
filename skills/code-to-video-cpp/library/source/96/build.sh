#!/bin/sh
set -eu
cd "$(dirname "$0")"
clang++ -std=c++20 -O3 -ffast-math main.cpp -o scratch/printer
mv scratch/printer render
