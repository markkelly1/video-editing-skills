# The Other Pews

The younger sister gives away the joke. Adjust the glance and smile in `sisters.hpp`, the eyelids and hair in `portraiture.hpp` or the moving light in `projection.hpp`. Keep `FINE=1` for the original 3 × 3 sampling.

Use Bash, clang++ with C++20, FFmpeg with libx264 and ffprobe. Run either command inside this folder.

    bash run.sh --preview 82
    bash run.sh

The preview writes `preview-82.png`. Choose any frame from 0 to 143.
The film writes `transfer.mp4`, a silent 1024 × 576 H.264 print with 144 frames at 24 fps (6 seconds).

Each command compiles `shot.cpp` once and streams the picture directly to FFmpeg. No external media are needed. Move existing outputs before repeating a command. Compiler, processor and encoder differences can affect the result.
