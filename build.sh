#!/bin/bash
set -eu
cd "$(dirname "$0")"
g++ -std=c++17 -march=native -ffast-math -O3 -Wno-narrowing main.cpp -l:libcairo.so.2 -l:libfftw3f.so.3 -o river
