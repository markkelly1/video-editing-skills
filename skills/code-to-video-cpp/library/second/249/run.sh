#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
unset STUDY_CONTROL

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
clang++ -O3 -std=c++20 -ffast-math -fno-math-errno main.cpp -o "$temp/render"
source_args=(-nostdin -hide_banner -loglevel error -filter_threads 1 -threads 1
             -f rawvideo -pix_fmt rgb24 -s 1280x720 -framerate 24 -i pipe:0 -an)
if [[ $count == 1 ]]; then
    encode=(-frames:v 1 -threads 1 -c:v png)
else
    encode=(-vf scale=w=1024:h=576:flags=spline+accurate_rnd+full_chroma_int:out_color_matrix=bt709,format=yuv420p -c:v libx264 -threads 1 -preset medium -crf 13 -x264-params threads=1:lookahead_threads=1 -colorspace bt709 -color_primaries bt709 -color_trc bt709 -movflags +faststart)
fi
"$temp/render" 1280 720 "$first" "$count" |
    ffmpeg "${source_args[@]}" "${encode[@]}" "$temp/$out"
if [[ $count != 1 ]]; then
    actual=$(ffprobe -v error -select_streams v:0 -show_entries stream=nb_frames \
        -of default=nw=1:nk=1 "$temp/$out")
    [[ $actual == "$count" ]] || { echo "Incomplete film" >&2; exit 1; }
fi
ln "$temp/$out" "$out"
echo "$out"
