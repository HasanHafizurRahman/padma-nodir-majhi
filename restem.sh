#!/bin/bash
# Recreate the 64-second sound beds separately so they cannot overwrite the 55-second masters.
set -euo pipefail
cd "$(dirname "$0")"
export OPENBLAS_NUM_THREADS=1
mkdir -p stems
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cp sound.py squall.py breath.py "$tmp"
(
 cd "$tmp"
 mkdir -p audio
 python3 squall.py
 python3 breath.py
)
for k in water wind rain thunder insects_birds wood_rope human score; do
 ffmpeg -nostdin -y -v error -i "$tmp/audio/$k.wav" -c:a flac -compression_level 4 "stems/$k.flac"
done
