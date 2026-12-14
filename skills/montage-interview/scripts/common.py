"""Shared helpers for the interview editing pipeline (no third-party deps but numpy)."""
import json
import os
import shutil
import subprocess
import sys
from pathlib import Path

import numpy as np

if hasattr(sys.stdout, "reconfigure"):
    sys.stdout.reconfigure(encoding="utf-8", errors="replace")
    sys.stderr.reconfigure(encoding="utf-8", errors="replace")


def _find(tool):
    found = shutil.which(tool)
    if found:
        return found
    for folder in (r"C:\Program Files\Shutter Encoder\app\Library",):
        candidate = Path(folder) / f"{tool}.exe"
        if candidate.exists():
            return str(candidate)
    sys.exit(f"{tool} not found: install FFmpeg or Shutter Encoder.")


FFMPEG = _find("ffmpeg")
FFPROBE = _find("ffprobe")


def run(cmd, cwd=None):
    """Run a command, stopping with its stderr tail if it fails."""
    done = subprocess.run(cmd, cwd=cwd, capture_output=True)
    if done.returncode != 0:
        tail = done.stderr.decode("utf-8", "replace")[-3000:]
        sys.exit(f"FAILED: {' '.join(map(str, cmd))[:600]}\n{tail}")
    return done


def probe_duration(path):
    out = run([FFPROBE, "-v", "error", "-show_entries", "format=duration",
               "-of", "default=nw=1:nk=1", str(path)]).stdout
    return float(out.strip())


def load_audio(path, sr=8000, start=None, dur=None, channel=None):
    """Decode audio to a float32 array. channel=None mixes to mono, else 0/1 picks L/R."""
    cmd = [FFMPEG, "-v", "error", "-nostdin"]
    if start is not None:
        cmd += ["-ss", f"{start:.3f}"]
    if dur is not None:
        cmd += ["-t", f"{dur:.3f}"]
    cmd += ["-i", str(path), "-map", "0:a:0"]
    if channel is None:
        cmd += ["-ac", "1"]
    else:
        cmd += ["-af", f"pan=mono|c0=c{channel}"]
    cmd += ["-ar", str(sr), "-f", "f32le", "-"]
    return np.frombuffer(run(cmd).stdout, dtype=np.float32).copy()


def read_json(path):
    return json.loads(Path(path).read_text(encoding="utf-8"))


def write_json(path, data):
    Path(path).write_text(json.dumps(data, indent=2, ensure_ascii=False), encoding="utf-8")


def project_paths(project_dir):
    root = Path(project_dir).resolve()
    os.makedirs(root / "work", exist_ok=True)
    return root, root / "project.json", root / "work"


def src_time(sync_entry, master_t):
    """Convert a master-timeline time into this source's own time, drift included."""
    return (master_t - sync_entry["offset"]) / (1.0 + sync_entry["drift"])
