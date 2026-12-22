#!/bin/bash
# Rehearse from the archived cues, without rendering any pictures.
set -euo pipefail
cd "$(dirname "$0")"
export OPENBLAS_NUM_THREADS=1
mkdir -p audio
bash restem.sh
python3 current.py
python3 performance.py
python3 arrangement.py
python3 mix.py
