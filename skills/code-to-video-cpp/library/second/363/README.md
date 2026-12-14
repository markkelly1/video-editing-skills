# Pink Grapefruit

The tusk catches the grapefruit. Adjust the fruit, walrus and dents together in `grapefruit.hpp`. The loop in `studio.cpp` holds each pose for two frames.

Use Bash, clang++ with C++20, FFmpeg with libx264 and ffprobe. Run either command inside this folder.

    bash run.sh --preview 72
    bash run.sh

The preview writes `preview-72.png`. Choose any frame from 0 to 131.
The film writes `transfer.mp4`, a silent 1024 × 576 H.264 print with 132 frames at 24 fps (5.5 seconds).

Each command compiles `studio.cpp` once and streams the picture directly to FFmpeg. No external media are needed. Move existing outputs before repeating a command. Compiler, processor and encoder differences can affect the result.
