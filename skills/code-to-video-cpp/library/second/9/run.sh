#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
unset HOLD NO_EXPOSURE OBLIQUE STUDY_CONTROL

frames=144
if [[ $# == 0 ]]; then
    first=0
    count=$frames
    out=transfer.mp4
elif [[ $# == 2 && $1 == --preview && $2 =~ ^[0-9]{1,3}$ && 10#$2 -lt $frames ]]; then
    first=$((10#$2))
    count=1
    out=preview-$first.png
else
    echo "Use bash run.sh or bash run.sh --preview FRAME (0 to $((frames-1)))" >&2
    exit 2
fi
if [[ -e $out || -L $out ]]; then
    echo "Move $out or choose a fresh folder before rendering." >&2
    exit 1
fi

temp=$(mktemp -d .render.XXXXXXXX)
trap 'rm -rf "$temp"' EXIT
clang++ -std=c++20 -O3 -ffast-math -fno-math-errno -Wall -Wextra -Wno-unused-parameter main.cpp -o "$temp/render"
source_args=(-nostdin -hide_banner -loglevel error -filter_threads 1 -threads 1
             -f rawvideo -pix_fmt rgb24 -s 1024x576 -framerate 24 -i pipe:0 -an)
if [[ $count == 1 ]]; then
    encode=(-frames:v 1 -threads 1 -c:v png)
else
    encode=(-vf scale=out_color_matrix=bt709:out_range=tv,format=yuv420p -c:v libx264 -threads 1 -tune film -preset fast -crf 14 -g 24 -colorspace bt709 -color_trc bt709 -color_primaries bt709 -movflags +faststart -metadata title=Matins)
fi
"$temp/render" 1024 576 "$first" "$count" 2 |
    ffmpeg "${source_args[@]}" "${encode[@]}" "$temp/$out"
if [[ $count != 1 ]]; then
    actual=$(ffprobe -v error -select_streams v:0 -show_entries stream=nb_frames \
        -of default=nw=1:nk=1 "$temp/$out")
    [[ $actual == "$count" ]] || { echo "Incomplete film" >&2; exit 1; }
fi
ln "$temp/$out" "$out"
echo "$out"
