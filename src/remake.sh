#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")"
mkdir -p ../work ../deliver
bash sky.sh
bash build.sh
python3 overlay.py first
cp ../work/first.mp4 ../work/process.mp4
python3 overlay.py last
python3 overlay.py cover
bash poster.sh
python3 export_models.py
if [ ! -f ../work/score.wav ];then python3 score.py;fi
bash finish.sh
