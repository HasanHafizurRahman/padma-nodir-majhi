#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p listening
for part in audio/stems/*.wav audio/master.wav audio/ambience.wav;do
  name=$(basename "$part" .wav)
  ffmpeg -v error -y -nostdin -threads 2 -i "$part" -c:a flac -compression_level 6 "listening/$name.flac"
  a=$(ffmpeg -nostdin -v error -i "$part" -f s24le -|sha256sum)
  b=$(ffmpeg -nostdin -v error -i "listening/$name.flac" -f s24le -|sha256sum)
  test "$a" = "$b"
done
