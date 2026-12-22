#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
g++ -std=c++17 -march=native -O2 -ffast-math -Wno-narrowing survey.cpp -l:libcairo.so.2 -l:libfftw3f.so.3 -o survey
./survey
