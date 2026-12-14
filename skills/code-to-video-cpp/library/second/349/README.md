# Pisces

The iris clicks shut. Change the blade mechanism in `optics.inc`, the shell and gold ornaments in `inlay.inc` or the reflections in `iris.inc`. The fast detent uses four shutter samples in `run.cpp`.

Use Bash, clang++ with C++20, FFmpeg with libx264 and ffprobe. Run either command inside this folder.

    bash run.sh --preview 102
    bash run.sh

The preview writes `preview-102.png`. Choose any frame from 0 to 131.
The film writes `transfer.mp4`, a silent 1280 × 720 H.264 print with 132 frames at 24 fps (5.5 seconds).

Each command compiles `run.cpp` once and streams the picture directly to FFmpeg. No external media are needed. Move existing outputs before repeating a command. Compiler, processor and encoder differences can affect the result.
