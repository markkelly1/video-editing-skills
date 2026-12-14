# Printing a film from source

## Choose the production method

Reuse an existing printer if the film already has one. Use low resolution to explore blocking. Choose the final renderer by testing whether the hardest action looks convincing through the actual lens. Instance distant geometry where appropriate. Resolve a close interaction with depth, deformation and shared light. Use a second camera or ray tracing for a reflection with story information. A diagram can use paths. Keep character surfaces dimensional. A simulation may need a separate bake. Preserve the requested toolchain and asset boundaries.

Derive time from integer frames. A cut can take frames 72–95 of a 96-frame action and place them at frames 48–71 of the movie. The actor continues from frame 72. Sound for that cut starts at edit frame 48. Compute sample boundaries by rounding **cumulative** edit frames × sample rate ÷ fps. Keep camera, subject and exposure on the same source clock. For a revision, preserve approved audio packets when the picture clock allows. If rebuilding, record the encoder, gain and priming adjustment. Check the first transient and a late one after decoding. Use reproducible seeds per entity. Seek or warm up to the correct simulation state when rendering a range. Check a frame rendered in isolation against the same frame in sequence.

## Protect the important exposures

Keep the camera, pose, materials, contacts and sound tied to one event time. If a cut slows the action, map each exposure back to that event. Evaluate moving objects and their reflections at the same subframe times. Clip triangles before perspective division. Keep the near plane as far forward as the nearest required surface permits. Long triangles crossing the camera plane can flash across a face or tyre even though isolated stills look clean.

On a retake, compare the actual disputed interval and both joins in the final encode. A single frame hash per shot can miss the defect. A shared C++ rebuild can change rounding in unrelated shots. Isolate a local fix where practical and check untouched picture and audio packets when continuity matters.

## Optional local printer

Use [print_film.py](../scripts/print_film.py) for a trusted local project that can supply final RGB frames in independent shots. It runs native executables. Inspect unfamiliar source and build it yourself. It needs Python 3.11+, FFmpeg with libx264, AAC and the standard analysis filters, and ffprobe. For layers, speed ramps, grades or transitions, implement them inside a shot or use the production's own pipeline.

Example project files are `cut.json`, `world/main.cpp` and optionally `music/main.cpp`. Build each unit as an executable named `render` in its own directory. This edit shows the first two seconds of an action and jumps to its last second.

```json
{
  "size": [1920, 1080],
  "fps": 24,
  "shots": [
    {"unit": "world", "shot": "high", "frames": 48, "total": 96},
    {"unit": "world", "shot": "high", "frames": 24, "start": 72, "total": 96}
  ]
}
```

Use positive even dimensions. A fractional rate can be a string such as `"24000/1001"`. `start` defaults to zero and `total` to `frames`. Declare all runtime files that affect the picture with `"inputs": ["world/light.map"]` at the top level or on the applicable shot. Paths are relative to the cut file. The printer cannot detect undeclared dependencies or changes in ambient settings.

**Picture.** The printer runs `./render SHOT WIDTH HEIGHT TOTAL FIRST COUNT` inside the unit's directory. Read the rate from `FILM_FPS`, parsing a possible fraction. For each local source frame from FIRST through FIRST + COUNT − 1, emit exactly WIDTH × HEIGHT × 3 bytes to stdout. Use packed top-down RGB, full range 0–255, already display encoded for Rec. 709. Send diagnostics to stderr. Declare a scene function called `paint` and include `<cstdio>`, `<string>` and `<vector>`. The entry point can be as small as this.

```cpp
int main(int argc, char** argv) {
    if (argc != 7) return 2;
    int w = std::stoi(argv[2]), h = std::stoi(argv[3]);
    int total = std::stoi(argv[4]), first = std::stoi(argv[5]), n = std::stoi(argv[6]);
    std::vector<unsigned char> rgb(std::size_t(w)*h*3);
    for (int f = first; f < first+n; ++f) {
        paint(argv[1], w, h, total, f, rgb.data());
        if (std::fwrite(rgb.data(), 1, rgb.size(), stdout) != rgb.size()) return 1;
    }
    return std::fflush(stdout) != 0;
}
```

**Optional sound.** Add `"audio_unit": "music"` to the top level. The printer runs `./render DURATION_SECONDS` in that directory for the whole edit. Write exactly `FILM_SAMPLES` stereo pairs at 48 kHz, interleaved L then R, little-endian 32-bit floats in [−1, 1] without headers. Use the environment's sample count even at fractional fps. Without an audio unit the MP4 has no sound track.

## Build, rehearse and finish

Set `SKILL` to the directory containing SKILL.md. From the project root, build each changed unit before printing. Use a fresh output name.

```sh
c++ -std=c++20 -O3 world/main.cpp -o world/render
python3 "$SKILL/scripts/print_film.py" cut.json rehearsal.mp4 --width 640 --crf 20
python3 "$SKILL/scripts/print_film.py" cut.json film-v1.mp4
python3 "$SKILL/scripts/print_film.py" cut.json film-v1.mp4 --verify
```

Measure a costly shot at final size. Account for unit threads, other work, cache and output space. Start with one job. Try `--jobs 2` when the machine has headroom. After interruption rerun the same command. Completed shots in `.film-cache` are checked by recipe and file digest. Keep that cache until the print is approved. The printer assembles a fast-start H.264 MP4, checks timestamps and decodes it before creating the named file by hard link on the destination filesystem.

`--verify` needs only the edit, print and media tools. Repeat the width override for a proxy. Verification checks the format and clock. Whole-track levels can flag severe mono cancellation but miss a single lost cue. A format check cannot establish which creative revision is on screen. Inspect the opening frame even if no black flag appears, investigate reported freezes, listen for masking and clipping, and screen important cuts at their real cadence. Verify the delivered file or player, record its checksum and retain the exact source and edit used.
