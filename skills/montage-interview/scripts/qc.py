"""Check a render: duration, loudness, black frames, and one labelled image per shot.

Usage: python qc.py <project_dir>
Writes work/qc/shots_NN.jpg (look at them: is the person shown the person speaking?).
"""
import re
import sys

from common import FFMPEG, probe_duration, project_paths, read_json, run


def main():
    root, _, work = project_paths(sys.argv[1])
    timeline = read_json(work / "timeline.json")
    final = root / "output" / "final.mp4"
    fps = timeline["fps"]
    expected = timeline["frames"] / fps
    actual = probe_duration(final)
    print(f"duration: {actual:.2f}s (expected {expected:.2f}s) {'OK' if abs(actual - expected) < 0.1 else 'MISMATCH'}")

    log = run([FFMPEG, "-hide_banner", "-nostats", "-nostdin", "-i", str(final), "-af", "ebur128=peak=true",
               "-f", "null", "-"]).stderr.decode("utf-8", "replace")
    integrated = float(re.findall(r"I:\s+(-?[\d.]+) LUFS", log)[-1])
    peak = float(re.findall(r"Peak:\s+(-?[\d.]+) dBFS", log)[-1])
    print(f"loudness: {integrated} LUFS, true peak {peak} dBFS "
          f"{'OK' if abs(integrated + 17) <= 1 and peak <= -1 else 'CHECK'}")

    log = run([FFMPEG, "-hide_banner", "-nostats", "-nostdin", "-i", str(final), "-an", "-vf",
               "blackdetect=d=0.3:pix_th=0.05", "-f", "null", "-"]).stderr.decode("utf-8", "replace")
    print("black:", re.findall(r"black_start:([\d.]+) black_end:([\d.]+)", log))

    qc = work / "qc"
    qc.mkdir(exist_ok=True)
    frames = [v["program_frame"] + v["frames"] // 2 for v in timeline["video"]]
    cols, rows = 6, 6
    for old in qc.glob("shots*.jpg"):
        old.unlink()
    # One sheet per batch: a single select over hundreds of frames overflows ffmpeg's parser.
    per_sheet = cols * rows
    for page, i in enumerate(range(0, len(frames), per_sheet), 1):
        batch = frames[i: i + per_sheet]
        first = batch[0]
        expr = "+".join(f"eq(n,{f - first})" for f in batch)
        t0 = first / fps
        run([FFMPEG, "-y", "-v", "error", "-nostdin", "-ss", f"{t0:.3f}", "-i", str(final), "-an", "-vf",
             f"select='{expr}',scale=320:-1,drawtext=fontfile=C\\\\:/Windows/Fonts/arialbd.ttf:"
             f"text='%{{pts\\:hms\\:{t0:.3f}}}':x=6:y=6:fontsize=18:fontcolor=white:box=1:boxcolor=black@0.6,"
             f"tile={cols}x{rows}", "-fps_mode", "vfr", "-frames:v", "1", "-q:v", "3",
             str(qc / f"shots_{page:02d}.jpg")])
    print("contact sheets:", ", ".join(p.name for p in sorted(qc.glob("shots_*.jpg"))))


if __name__ == "__main__":
    main()
