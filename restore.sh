#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p audio
for mix in master ambience;do
 ffmpeg -nostdin -loglevel error -y -i listening/$mix.flac -c:a pcm_s24le audio/$mix.wav
done
