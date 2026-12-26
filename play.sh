#!/bin/sh
# ./play.sh          play the version in this folder
# ./play.sh ep-01    play the version from one video, without touching your own changes
set -e
cd "$(dirname "$0")"
dir=.
if [ -n "$1" ]; then
  git rev-parse -q --verify "refs/tags/$1" >/dev/null || { echo "No version called $1. Try: git tag"; exit 1; }
  dir="build/versions/$1"
  [ -d "$dir" ] || git worktree add --detach "$dir" "$1"
fi
cmake -S "$dir" -B "$dir/build" >/dev/null
cmake --build "$dir/build"
[ -n "$BUILD_ONLY" ] || "$dir/build/nakhla"
