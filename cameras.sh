#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
g++ -std=c++17 -march=native -ffast-math -O2 -Wno-narrowing tracks.cpp -l:libcairo.so.2 -l:libfftw3f.so.3 -o tracks
./tracks >cameras.csv
