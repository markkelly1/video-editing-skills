"""Align every camera on the audio master by cross-correlating their sound.

Usage: python sync.py <project_dir>
Writes work/sync.json with, per source: master_time = offset + src_time * (1 + drift).
"""
import sys

import numpy as np

from common import load_audio, project_paths, read_json, write_json

SR = 8000
ENV_RATE = 100


def envelope(x):
    hop = SR // ENV_RATE
    n = len(x) // hop
    env = np.abs(x[: n * hop]).reshape(n, hop).mean(axis=1)
    env = np.log1p(env * 2000)
    onset = np.diff(env, prepend=env[0])
    return onset - onset.mean()


def correlate(a, b):
    """Return the (lag, score) that best places b inside a; score is peak / robust noise."""
    n = len(a) + len(b)
    n_fft = 1 << int(np.ceil(np.log2(n)))
    corr = np.fft.irfft(np.fft.rfft(a, n_fft) * np.conj(np.fft.rfft(b, n_fft)), n_fft)
    k = int(np.argmax(corr))
    noise = np.median(np.abs(corr)) + 1e-12
    return (k if k < n_fft / 2 else k - n_fft), float(corr[k] / noise)


def refine(master, src, offset, master_t, window=20.0, search=0.4):
    """Sample-accurate offset around master_t, starting from a coarse offset."""
    m0 = int(master_t * SR)
    w = int(window * SR)
    s = int(search * SR)
    s0 = int((master_t - offset) * SR)
    if s0 - s < 0 or s0 + w + s > len(src) or m0 + w > len(master):
        return None
    a = np.diff(master[m0: m0 + w])
    b = np.diff(src[s0 - s: s0 + w + s])
    if np.std(a) < 1e-5 or np.std(b) < 1e-5:
        return None
    corr = np.fft.irfft(np.fft.rfft(b, 2 * len(b)) * np.conj(np.fft.rfft(a, 2 * len(b))), 2 * len(b))
    corr = corr[: 2 * s]
    k = int(np.argmax(corr))
    score = float(corr[k] / (np.median(np.abs(corr)) + 1e-12))
    return offset - (k - s) / SR, score


def main():
    root, project_file, work = project_paths(sys.argv[1])
    project = read_json(project_file)
    master_path = project["audio_master"]
    print(f"master: {master_path}")
    master = load_audio(master_path, SR)
    master_env = envelope(master)
    result = {}
    for name, source in project["sources"].items():
        src = load_audio(source["path"], SR)
        lag, score = correlate(master_env, envelope(src))
        coarse = lag / ENV_RATE
        overlap_start = max(0.0, coarse)
        overlap_end = min(len(master) / SR, coarse + len(src) / SR)
        points = []
        for t in np.linspace(overlap_start + 15, overlap_end - 40, 9):
            found = refine(master, src, coarse, float(t))
            if found:
                points.append((float(t), found[0], found[1]))
        good = [p for p in points if p[2] > 8]
        if len(good) >= 3:
            ts = np.array([p[0] for p in good])
            offsets = np.array([p[1] for p in good])
            keep = np.abs(offsets - np.median(offsets)) < 0.05
            slope, intercept = np.polyfit(ts[keep], offsets[keep], 1)
            residual = float(np.max(np.abs(offsets[keep] - (slope * ts[keep] + intercept))))
        else:
            slope, intercept, residual = 0.0, coarse, None
        # offset(master_t) = intercept + slope*master_t, so solve for the src->master form.
        drift = slope / (1 - slope)
        result[name] = {"offset": float(intercept / (1 - slope)), "drift": float(drift),
                        "coarse_offset": coarse, "coarse_score": score,
                        "refined_points": len(good), "max_residual_s": residual,
                        "duration": len(src) / SR}
        print(f"{name}: offset {result[name]['offset']:.3f}s drift {drift * 1e6:.1f}ppm "
              f"score {score:.0f} points {len(good)}/{len(points)} residual {residual}")
    write_json(work / "sync.json", result)
    print("master duration", len(master) / SR)


if __name__ == "__main__":
    main()
