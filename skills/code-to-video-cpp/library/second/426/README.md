# Night Train • The Folded Alps

The camera drops to headlamp height as the town unfolds. Adjust the timing in `direct.hpp`, the terrace hinges in `valley.hpp`, the buildings in `town.hpp` or the train in `engine.hpp`.

Use Bash, clang++ with C++20, FFmpeg with libx264 and ffprobe. Run either command inside this folder.

    bash run.sh --preview 82
    bash run.sh

The preview writes `preview-82.png`. Choose any frame from 0 to 143. The film scales the 1536 × 864 render to 1024 × 576. The PNG preserves the full render.
The film writes `transfer.mp4`, a silent 1024 × 576 H.264 print with 144 frames at 24 fps (6 seconds).

Each command compiles `studio.cpp` once and streams the picture directly to FFmpeg. No external media are needed. Move existing outputs before repeating a command. Compiler, processor and encoder differences can affect the result.
