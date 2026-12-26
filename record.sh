#!/bin/sh
# Makes demo.mp4 (1920x1080, 60 fps) of the built-in demo run. Needs ffmpeg.
set -e
cd "$(dirname "$0")"
BUILD_ONLY=1 ./play.sh
rm -rf build/frames
./build/nakhla --record build/frames
ffmpeg -y -loglevel error -framerate 60 -i build/frames/shot-%04d.png -c:v libx264 -crf 14 -pix_fmt yuv420p build/demo.mp4
rm -rf build/frames
echo "Saved build/demo.mp4"
