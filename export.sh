#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p delivery
for mix in master ambience; do
 label=''
 if [[ "$mix" = 'ambience' ]]; then label='_ASMR'; fi
 ffmpeg -y -nostdin -v error -i audio/$mix.wav -ac 2 -ar 48000 -c:a aac -b:a 320k "audio/$mix.m4a"
 for camera in Portrait Landscape; do
  ffmpeg -nostdin -y -v error -i "prints/$camera.mp4" -i "audio/$mix.m4a" -map 0:v -map 1:a -t 44 -c copy \
    -bsf:v h264_metadata=colour_primaries=1:transfer_characteristics=1:matrix_coefficients=1:video_full_range_flag=0 \
    -color_primaries bt709 -color_trc bt709 -colorspace bt709 -movflags +faststart \
    "delivery/The_River_Remains_6C_${camera}${label}.mp4"
 done
done
