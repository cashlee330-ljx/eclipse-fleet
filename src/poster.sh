#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")"
mkdir -p ../work ../deliver
g++ -std=c++17 -O3 -ffast-math -march=native -w poster.cpp -o ../work/poster
../work/poster
python3 poster.py
