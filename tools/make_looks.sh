#!/bin/sh
# Makes the pictures of docs/looks.md. Needs g++, ImageMagick and fontconfig.
set -e
cd "$(dirname "$0")/.."
work=$(mktemp -d)
font=$(fc-match -f '%{file}' 'DejaVu Sans')
g++ -std=c++20 -O1 tools/looks.cpp -o "$work/looks"
for what in backgrounds hats eyes; do
  i=0
  [ $what = hats ] && i=1   # 0 is no hat
  set --
  while name=$("$work/looks" $what $i "$work/$what$i.ppm"); do
    set -- "$@" -label "$name" "$work/$what$i.ppm"
    i=$((i + 1))
  done
  magick montage "$@" -tile 6x -geometry +6+4 -background '#12151F' -fill '#E8ECF4' -font "$font" -pointsize 15 "pictures/$what.png"
done
rm -r "$work"
