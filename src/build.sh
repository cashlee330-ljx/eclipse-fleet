#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")"
mkdir -p ../work ../deliver
g++ -std=c++17 -march=native -O3 -ffast-math -w -fPIC -shared main.cpp -o ../work/engine.so
