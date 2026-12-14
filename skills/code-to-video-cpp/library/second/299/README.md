# The crossing

One eye passes behind a crest. Edit the tiger in `body.hpp` and `fur.hpp`. The split view in `camera.hpp` uses the projected horizon, with separate depth buffers for the water sheets in `delta.hpp`.

Use Bash, clang++ with C++20, FFmpeg with libx264 and ffprobe. Run either command inside this folder.

    bash run.sh --preview 118
    bash run.sh

The preview writes `preview-118.png`. Choose any frame from 0 to 143.
The film writes `transfer.mp4`, a silent 1152 × 648 H.264 print with 144 frames at 24 fps (6 seconds).

Each command compiles `main.cpp` once and streams the picture directly to FFmpeg. No external media are needed. Move existing outputs before repeating a command. Compiler, processor and encoder differences can affect the result.
