#!/bin/bash
# Native 24 fps, 50 s, each camera computed independently.
set -euo pipefail
cd "$(dirname "$0")"
export OPENBLAS_NUM_THREADS=1
python3 edit.py
bash build.sh
bash cameras.sh
bash lens.sh >gate.txt
python3 measure.py
python3 mechanics.py
python3 cuebook.py
python3 shots.py "${1:-4}"
if [[ "${RESCORE:-0}" == "1" ]];then bash remix.sh; else bash restore.sh; fi
bash print.sh
bash export.sh
python3 check.py
