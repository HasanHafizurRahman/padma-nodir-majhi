#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p prints
g++ -std=c++17 -O3 -march=native -ffast-math print.cpp -o colour
if [ "${1:-}" = test ];then exit 0;fi
develop(){
 if [[ $1 = 1 ]];then name=Portrait; size=1080x1920;else name=Landscape;size=1920x1080;fi
 ffmpeg -nostdin -v error -xerror -threads 2 -i renders/$name.mp4 -pix_fmt yuv420p -f rawvideo - | ./colour "$1" | \
 ffmpeg -y -nostdin -v error -threads 1 -f rawvideo -pixel_format yuv420p -s "$size" -framerate 24 -i - -an \
   -c:v libx264 -threads 3 -profile:v high -level 4.1 -crf 16.3 -preset veryfast -maxrate 12800k -bufsize 16000k \
   -x264-params 'aq-mode=3:aq-strength=0.88:deblock=-1,-1' -g 48 -colorspace bt709 -color_trc bt709 \
   -color_primaries bt709 -color_range tv -pix_fmt yuv420p -movflags +faststart prints/$name.tmp.mp4
 mv prints/$name.tmp.mp4 prints/$name.mp4
}
develop 1 & first=$!
develop 0
wait "$first"
