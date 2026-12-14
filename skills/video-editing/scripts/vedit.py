"""Small local helpers for cutting and checking video. Sources are only ever read.

probe FILE | sheet FILE OUT.jpg | words FILE OUT.json | silences FILE
cut EDL.json OUT.mp4 | joins EDL.json CUT.mp4 OUT.jpg | loudness FILE
"""
import argparse
import json
import math
import re
import subprocess
import sys
import tempfile
from fractions import Fraction
from pathlib import Path


def run(cmd, binary=False):
    p = subprocess.run([str(c) for c in cmd], capture_output=True)
    if p.returncode:
        sys.exit(f"{cmd[0]} failed:\n" + p.stderr.decode("utf-8", "replace")[-2000:])
    return p.stdout if binary else (p.stdout + p.stderr).decode("utf-8", "replace")


def info(path):
    if not Path(path).is_file():
        sys.exit(f"not found: {path}")
    d = json.loads(run(["ffprobe", "-v", "error", "-show_format", "-show_streams", "-of", "json", path],
                       binary=True))
    v = next((s for s in d["streams"] if s["codec_type"] == "video"
              and not s.get("disposition", {}).get("attached_pic")), None)
    a = next((s for s in d["streams"] if s["codec_type"] == "audio"), None)
    fps = Fraction(v["avg_frame_rate"]) if v and not v["avg_frame_rate"].startswith("0/") else Fraction(25)
    return {"duration": float(d["format"]["duration"]), "video": v, "audio": a, "fps": fps}


def window(a):
    return ((["-ss", a.start] if a.start else [])
            + (["-to", a.end] if a.end is not None else []))


def probe(a):
    i = info(a.file)
    v, s = i["video"], i["audio"]
    print(f"duration {i['duration']:.2f}s")
    if v:
        print(f"video {v['width']}x{v['height']} {float(i['fps']):.3f} fps {v['codec_name']} "
              f"{v.get('pix_fmt')} transfer={v.get('color_transfer', 'unknown')}")
        if v.get("r_frame_rate") != v.get("avg_frame_rate"):
            print("note: possibly variable frame rate; cut converts it to a constant rate")
    print(f"audio {s['codec_name']} {s['sample_rate']} Hz {s['channels']} ch" if s else "no audio")


def grab(path, t, width):
    import cv2
    import numpy as np
    raw = run(["ffmpeg", "-v", "error", "-ss", f"{max(t, 0):.4f}", "-i", path, "-frames:v", 1,
               "-vf", f"scale={width}:-2", "-f", "image2pipe", "-c:v", "png", "-"], binary=True)
    return cv2.imdecode(np.frombuffer(raw, np.uint8), cv2.IMREAD_COLOR) if raw else None


def grid(cells, columns, out):
    import cv2
    import numpy as np
    cells = [(im, label) for im, label in cells if im is not None]
    if not cells:
        sys.exit("no frames could be read")
    for im, label in cells:
        for colour, weight in (((0, 0, 0), 4), ((255, 255, 255), 1)):
            cv2.putText(im, label, (8, 22), cv2.FONT_HERSHEY_SIMPLEX, 0.55, colour, weight, cv2.LINE_AA)
    images = [c[0] for c in cells]
    while len(images) % columns:
        images.append(np.zeros_like(images[0]))
    rows = [np.hstack(images[i:i + columns]) for i in range(0, len(images), columns)]
    ok, data = cv2.imencode(".jpg", np.vstack(rows))
    Path(out).write_bytes(data.tobytes())  # imwrite fails on some non-ASCII Windows paths
    print(f"wrote {out}: look at it")


def sheet(a):
    end = a.end if a.end is not None else info(a.file)["duration"]
    step = (end - a.start) / a.count
    times = [a.start + step * (n + 0.5) for n in range(a.count)]
    grid([(grab(a.file, t, 400), f"{t:.2f}s") for t in times], a.columns, a.out)


def words(a):
    import numpy as np
    from faster_whisper import WhisperModel
    raw = run(["ffmpeg", "-v", "error", "-i", a.file, "-vn", "-ac", 1, "-ar", 16000, "-f", "f32le", "-"],
              binary=True)
    model = WhisperModel(a.model, device="cpu", compute_type="int8", local_files_only=not a.download)
    segs, meta = model.transcribe(np.frombuffer(raw, np.float32), language=a.language, word_timestamps=True,
                                  vad_filter=True, condition_on_previous_text=False)
    result, lines = [], []
    for s in segs:
        result.append({"s": round(s.start, 3), "e": round(s.end, 3), "text": s.text.strip(),
                       "words": [{"w": w.word.strip(), "s": round(w.start, 3), "e": round(w.end, 3)}
                                 for w in s.words or []]})
        lines.append(f"[{s.start:8.2f} - {s.end:8.2f}] {s.text.strip()}")
    out = Path(a.out)
    out.write_text(json.dumps({"language": meta.language, "segments": result}, ensure_ascii=False, indent=1),
                   encoding="utf-8")
    out.with_suffix(".txt").write_text("\n".join(lines), encoding="utf-8")
    print(f"{len(result)} segments, {meta.language}: {out} and {out.with_suffix('.txt')}")


def measure(a):
    text = run(["ffmpeg", "-hide_banner", *window(a), "-i", a.file, "-vn", "-af", "ebur128=peak=true",
                "-f", "null", "-"])
    return text[text.rfind("Summary:"):]


def silences(a):
    if a.db is None:
        # A fixed threshold treats a quietly recorded voice as silence, so follow the recording's level.
        a.start, a.end = 0.0, None
        m = re.search(r"I:\s+(-?[\d.]+) LUFS", measure(a))
        a.db = round(min(-35.0, float(m[1]) - 14), 1) if m else -35.0
    text = run(["ffmpeg", "-hide_banner", "-i", a.file, "-vn", "-af",
                f"silencedetect=noise={a.db}dB:d={a.min}", "-f", "null", "-"])
    starts = [max(0.0, float(x)) for x in re.findall(r"silence_start: (-?[\d.]+)", text)]
    ends = [float(x) for x in re.findall(r"silence_end: ([\d.]+)", text)]
    ends += [info(a.file)["duration"]] * (len(starts) - len(ends))
    for s, e in zip(starts, ends):
        print(f"{s:9.3f} {e:9.3f}  {e - s:6.3f}s")
    print(f"{len(starts)} quiet stretches below {a.db} dB lasting {a.min}s or more")


def load_edl(path):
    d = json.loads(Path(path).read_text(encoding="utf-8"))
    src = Path(d["source"])
    src = src if src.is_absolute() else Path(path).resolve().parent / src
    i = info(src)
    if not i["video"] or not d["keeps"]:
        sys.exit("the EDL needs a source with video and at least one keep")
    fps, keeps = i["fps"], []
    for n, k in enumerate(d["keeps"], 1):
        if not 0 <= k["in"] < k["out"] <= i["duration"] + 0.05:
            sys.exit(f"keep {n}: {k['in']} to {k['out']} is outside 0 to {i['duration']:.2f}s or reversed")
        first, last = round(k["in"] * fps), round(min(k["out"], i["duration"]) * fps)
        if last <= first:
            sys.exit(f"keep {n} is shorter than one frame")
        keeps.append((first, last))
    return src, i, fps, keeps


def cut(a):
    src, i, fps, keeps = load_edl(a.edl)
    if Path(a.out).resolve() == src.resolve():
        sys.exit("refusing to overwrite the source")
    if Path(a.out).exists() and not a.force:
        sys.exit(f"{a.out} exists; choose another name or pass --force")
    parts, tags = [], ""
    for n, (f, l) in enumerate(keeps):
        s, e = float(f / fps), float(l / fps)
        # Count frames rather than seconds: rounded times lose a frame here and there, and sync drifts.
        parts.append(f"[0:v:0]fps={fps}:start_time=0,trim=start_frame={f}:end_frame={l},setpts=PTS-STARTPTS[v{n}]")
        tags += f"[v{n}]"
        if i["audio"]:
            d = min(a.fade / 1000, (e - s) / 4)
            parts.append(f"[0:a:0]atrim=start={s:.6f}:end={e:.6f},asetpts=PTS-STARTPTS,"
                         f"afade=t=in:d={d:.4f},afade=t=out:st={e - s - d:.6f}:d={d:.4f}[a{n}]")
            tags += f"[a{n}]"
    scale = ",scale=-2:480" if a.preview else ""
    parts.append(f"{tags}concat=n={len(keeps)}:v=1:a={int(bool(i['audio']))}[vc]" + ("[ac]" if i["audio"] else ""))
    parts.append(f"[vc]fps={fps},format=yuv420p{scale}[vo]")
    with tempfile.TemporaryDirectory() as tmp:
        graph = Path(tmp) / "graph.txt"
        graph.write_text(";\n".join(parts), encoding="utf-8")
        run(["ffmpeg", "-y", "-v", "error", "-i", src, "-/filter_complex", graph, "-map", "[vo]",
             *(["-map", "[ac]", "-c:a", "aac", "-b:a", "192k"] if i["audio"] else []),
             "-c:v", "libx264", "-preset", "veryfast" if a.preview else "medium",
             "-crf", 28 if a.preview else 17, "-movflags", "+faststart", a.out])
    want = sum(l - f for f, l in keeps)
    got = int(json.loads(run(["ffprobe", "-v", "error", "-select_streams", "v:0", "-count_packets", "-show_entries",
                              "stream=nb_read_packets", "-of", "json", a.out], binary=True))
              ["streams"][0]["nb_read_packets"])
    print(f"{a.out}: {float(got / fps):.2f}s from {i['duration']:.2f}s, {len(keeps)} parts")
    if want != got:
        print(f"WARNING: expected {want} frames, got {got}; check sync before using this file")


def joins(a):
    import numpy as np
    _, i, fps, keeps = load_edl(a.edl)
    audio = None
    if info(a.cut)["audio"]:
        audio = np.frombuffer(run(["ffmpeg", "-v", "error", "-i", a.cut, "-vn", "-ac", 1, "-ar", 16000,
                                   "-f", "f32le", "-"], binary=True), np.float32)

    def level(s, e):
        x = audio[max(0, int(s * 16000)):int(e * 16000)]
        return 20 * math.log10(max(float(np.sqrt(np.mean(x * x))) if len(x) else 0, 1e-5))

    total = float(sum(l - f for f, l in keeps) / fps)
    if audio is not None:
        for name, s, e, ref in (("opening", 0.015, 0.06, level(0, 1.5)),
                                ("ending", total - 0.06, total - 0.015, level(total - 1.5, total))):
            v = level(s, e)
            print(f"{name}: {v:.1f} dB" + ("  CHECK: speech-level sound right at the edge"
                                           if v > ref - 6 and v > -60 else ""))
    t, cells, frame = Fraction(0), [], float(1 / fps)
    for n, (f, l) in enumerate(keeps[:-1], 1):
        t += (l - f) / fps
        s, line = float(t), f"join {n} at {float(t):8.2f}s"
        if audio is not None:
            # Skip the fade itself, then compare the edges with nearby speech.
            before, after = level(s - 0.06, s - 0.015), level(s + 0.015, s + 0.06)
            ref = level(s - 1.5, s + 1.5)
            line += f"  before {before:6.1f} dB  after {after:6.1f} dB"
            loud = [name for name, v in (("out", before), ("in", after)) if v > ref - 6 and v > -60]
            if loud:
                line += f"  CHECK: speech-level sound right at the {' and '.join(loud)} edge"
        print(line)
        cells += [(grab(a.cut, s - 1.5 * frame, 400), f"{n} out {s:.2f}s"),
                  (grab(a.cut, s + 0.5 * frame, 400), f"{n} in")]
    if cells:
        grid(cells, 4, a.out)
    else:
        print("only one part, so there are no joins to show")


def loudness(a):
    summary = measure(a)
    for label, pattern, unit in (("integrated", r"I:\s+(\S+) LUFS", "LUFS"), ("range", r"LRA:\s+(\S+) LU", "LU"),
                                 ("true peak", r"Peak:\s+(\S+) dBFS", "dBTP")):
        m = re.search(pattern, summary)
        print(f"{label}: {m[1] if m else 'not measured'} {unit}")


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = p.add_subparsers(dest="cmd", required=True)

    def add(fn, *names):
        q = sub.add_parser(fn.__name__)
        q.set_defaults(fn=fn)
        for n in names:
            q.add_argument(n)
        return q

    add(probe, "file")
    q = add(sheet, "file", "out")
    q.add_argument("--count", type=int, default=16)
    q.add_argument("--columns", type=int, default=4)
    r = add(loudness, "file")
    for x in (q, r):
        x.add_argument("--start", type=float, default=0.0)
        x.add_argument("--end", type=float)
    q = add(words, "file", "out")
    q.add_argument("--model", default="small")
    q.add_argument("--language", help="en, fr...; detected when omitted")
    q.add_argument("--download", action="store_true", help="allow fetching the speech model the first time")
    q = add(silences, "file")
    q.add_argument("--db", type=float, help="threshold; set from the recording's loudness when omitted")
    q.add_argument("--min", type=float, default=0.3)
    q = add(cut, "edl", "out")
    q.add_argument("--fade", type=float, default=10, help="audio fade at each edge, in ms")
    q.add_argument("--preview", action="store_true")
    q.add_argument("--force", action="store_true")
    add(joins, "edl", "cut", "out")
    a = p.parse_args()
    a.fn(a)


if __name__ == "__main__":
    main()
