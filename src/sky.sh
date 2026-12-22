#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")"
mkdir -p ../work ../deliver
g++ -O3 -ffast-math -march=native -std=c++17 sky.cpp -o ../work/sky
for k in 0 1 2 3;do ../work/sky $k; convert -size 3072x1728 -depth 8 rgb:../work/sky$k.raw -resize 800x ../work/bg$k.jpg;done
