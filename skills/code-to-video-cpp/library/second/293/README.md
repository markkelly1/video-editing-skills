# Interval

The coloured patches align above the pool. In `air.cpp`, edit the gust in `Bundle::drape` and the overlap in `Bundle::entrain`. The transparency pass in `loom.hpp` preserves individual samples along the stitched edges.

Use Bash, clang++ with C++20, FFmpeg with libx264 and ffprobe. Run either command inside this folder.

    bash run.sh --preview 74
    bash run.sh

The preview writes `preview-74.png`. Choose any frame from 0 to 143.
The film writes `transfer.mp4`, a silent 1024 × 576 H.264 print with 144 frames at 24 fps (6 seconds).

Each command compiles `air.cpp` once and streams the picture directly to FFmpeg. No external media are needed. Move existing outputs before repeating a command. Compiler, processor and encoder differences can affect the result.
