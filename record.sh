#!/bin/sh
# Films the game. Needs ffmpeg.
#   ./record.sh wide demo        build/demo-wide.mp4     1920x1080, for YouTube
#   ./record.sh tall demo        build/demo-tall.mp4     1080x1920, for Shorts, TikTok and Reels
#   ./record.sh wide layers      the stadium built up layer by layer
#   ./record.sh tall layers
set -e
cd "$(dirname "$0")"
shape=${1:-wide}; what=${2:-demo}
frames="build/frames-$what-$shape"
flags=""
[ "$shape" = tall ] && flags="--tall"
[ "$what" = layers ] && flags="$flags --layers"
BUILD_ONLY=1 ./play.sh
rm -rf "$frames"
./build/nakhla $flags --record "$frames"
ffmpeg -y -loglevel error -framerate 60 -i "$frames"/shot-%04d.png -vf scale=iw*4:ih*4:flags=neighbor -c:v libx264 -crf 14 -pix_fmt yuv420p "build/$what-$shape.mp4"
rm -rf "$frames"
echo "Saved build/$what-$shape.mp4"
