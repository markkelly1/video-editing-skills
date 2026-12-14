"""Label who speaks each word, from the sound's arrival delay between two camera mics.

Two people sitting apart give two distinct delays, which is far more reliable than
loudness when cameras use on-board mics. Needs two sources listed in project.json as
"speaker_pair": ["guest", "host"].

Usage: python speakers.py <project_dir>
Writes work/words.json and work/transcript_speakers.txt with clusters A (smaller delay)
and B. Read the text, then set "speaker_map": {"A": "guest", "B": "host"} in project.json.
"""
import sys

import numpy as np

from common import load_audio, project_paths, read_json, src_time, write_json

SR = 16000
WINDOW = SR
HOP = SR // 4
MAX_LAG = int(0.03 * SR)


def lags_over_time(a, b):
    times, lags = [], []
    hann = np.hanning(WINDOW)
    for i in range(0, min(len(a), len(b)) - WINDOW, HOP):
        x, y = a[i: i + WINDOW], b[i: i + WINDOW]
        if np.sqrt((x ** 2).mean()) < 0.004:
            continue
        cross = np.fft.rfft(x * hann, 2 * WINDOW) * np.conj(np.fft.rfft(y * hann, 2 * WINDOW))
        cross /= np.abs(cross) + 1e-9
        corr = np.fft.irfft(cross, 2 * WINDOW)
        corr = np.concatenate((corr[-MAX_LAG:], corr[: MAX_LAG + 1]))
        k = int(np.argmax(corr))
        if corr[k] / (np.median(np.abs(corr)) + 1e-9) >= 6:
            times.append((i + WINDOW / 2) / SR)
            lags.append((k - MAX_LAG) / SR * 1000)
    return np.array(times), np.array(lags)


def remove_clock_drift(times, lags):
    """Camera clocks drift, sliding both delay clusters together. Find the slope that
    makes the delay histogram sharpest, and subtract it."""
    best_slope, best_score = 0.0, -1.0
    t = times - times.mean()
    for slope in np.linspace(-0.02, 0.02, 801):  # ms per second
        hist, _ = np.histogram(lags - slope * t, bins=np.arange(-40, 40, 0.5))
        score = float((hist.astype(np.float64) ** 2).sum())
        if score > best_score:
            best_slope, best_score = float(slope), score
    print(f"clock drift between the two cameras: {best_slope * 60:+.3f} ms/min")
    return lags - best_slope * t


def two_centres(lags):
    """1-D k-means with k=2, seeded on the outer quantiles."""
    low, high = np.percentile(lags, [10, 90])
    for _ in range(30):
        near_low = np.abs(lags - low) <= np.abs(lags - high)
        if near_low.all() or (~near_low).all():
            break
        low, high = np.median(lags[near_low]), np.median(lags[~near_low])
    return float(low), float(high)


def stamp(t):
    return f"{int(t // 60):02d}:{t % 60:05.2f}"


def main():
    root, project_file, work = project_paths(sys.argv[1])
    project = read_json(project_file)
    sync = read_json(work / "sync.json")
    transcript = read_json(work / "transcript.json")
    first, second = project["speaker_pair"]

    start = max(sync[first]["offset"], sync[second]["offset"]) + 1
    end = min(sync[first]["offset"] + sync[first]["duration"],
              sync[second]["offset"] + sync[second]["duration"]) - 1
    a = load_audio(project["sources"][first]["path"], SR, src_time(sync[first], start), end - start)
    b = load_audio(project["sources"][second]["path"], SR, src_time(sync[second], start), end - start)
    times, lags = lags_over_time(a, b)
    times += start
    lags = remove_clock_drift(times, lags)
    median = np.median(lags)
    keep = np.abs(lags - median) < 15
    times, lags = times[keep], lags[keep]
    low, high = two_centres(lags)
    print(f"delay clusters: A={low:.1f}ms B={high:.1f}ms, separation {high - low:.1f}ms, "
          f"{len(lags)} usable windows")
    if high - low < 1.5:
        print("WARNING: clusters too close, speaker labels will be unreliable.")
    is_b = np.abs(lags - high) < np.abs(lags - low)

    words, lines = [], []
    for seg in transcript["segments"]:
        line_words = []
        for w in seg["words"]:
            mask = (times >= w["s"] - 0.45) & (times <= w["e"] + 0.45)
            vote = float(is_b[mask].mean()) if mask.any() else None
            words.append({**w, "vote_b": vote, "spk": None})
            line_words.append(words[-1])
        lines.append(line_words)

    # Fill unknown words from neighbours, then remove flickers shorter than 3 words.
    last = "A"
    for w in words:
        if w["vote_b"] is None or abs(w["vote_b"] - 0.5) < 0.1:
            w["spk"] = last
        else:
            w["spk"] = "B" if w["vote_b"] > 0.5 else "A"
        last = w["spk"]
    i = 0
    while i < len(words):
        j = i
        while j < len(words) and words[j]["spk"] == words[i]["spk"]:
            j += 1
        if j - i < 3 and i > 0 and j < len(words) and words[i - 1]["spk"] == words[j]["spk"]:
            for k in range(i, j):
                words[k]["spk"] = words[j]["spk"]
        i = j
    write_json(work / "words.json", words)

    out, current, buffer, begin = [], None, [], 0.0
    for w in words:
        if w["spk"] != current:
            if buffer:
                out.append(f"[{stamp(begin)}] {current}: {' '.join(buffer)}")
            current, buffer, begin = w["spk"], [], w["s"]
        buffer.append(w["w"])
    if buffer:
        out.append(f"[{stamp(begin)}] {current}: {' '.join(buffer)}")
    (work / "transcript_speakers.txt").write_text("\n".join(out), encoding="utf-8")
    print(f"{len(words)} words, {len(out)} turns")


if __name__ == "__main__":
    main()
