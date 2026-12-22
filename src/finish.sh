#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")"
mkdir -p ../work ../deliver
cd ../work
ffmpeg -v error -y -i process.mp4 -i score.wav -map 0:v -map 1:a -t 25 -c:v copy -c:a aac -b:a 224k -movflags +faststart '../deliver/日蚀线-构思与建模25秒.mp4'
ffmpeg -v error -y -i last.mp4 -ss 25 -i score.wav -map 0:v -map 1:a -t 21 -c:v copy -c:a aac -b:a 224k -movflags +faststart '../deliver/日蚀线-舰队大战21秒.mp4'
printf "file 'process.mp4'\nfile 'last.mp4'\n" > list.txt
ffmpeg -loglevel error -y -f concat -safe 0 -i list.txt -i score.wav -map 0:v -map 1:a -c:v copy -c:a aac -b:a 224k -movflags +faststart '../deliver/日蚀线-46秒高码率母版.mp4'
ffmpeg -loglevel error -y -threads 2 -i '../deliver/日蚀线-46秒高码率母版.mp4' -c:v libx264 -crf 19 -threads 2 -maxrate 17M -bufsize 20M -preset veryfast -profile:v high -level 4.1 -g 48 -force_key_frames 4,9,14,18,22,25,29,32.5,36.5,40,43.5 -c:a copy -movflags +faststart '../deliver/日蚀线-46秒横屏.mp4'
