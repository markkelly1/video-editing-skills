# Radius

The strip lights bend around the spinning hub. Edit the metalwork in `shot.cpp`, the chain and gearing in `drive.hpp` or the deceleration and shutter samples in `lighting.hpp`. Frame 91 shows the entire track bike.

Use Bash, clang++ with C++20, FFmpeg with libx264 and ffprobe. Run either command inside this folder.

    bash run.sh --preview 9
    bash run.sh

The preview writes `preview-9.png`. Choose any frame from 0 to 143.
The film writes `transfer.mp4`, a silent 1024 × 576 H.264 print with 144 frames at 24 fps (6 seconds).

Each command compiles `shot.cpp` once and streams the picture directly to FFmpeg. No external media are needed. Move existing outputs before repeating a command. Compiler, processor and encoder differences can affect the result.
