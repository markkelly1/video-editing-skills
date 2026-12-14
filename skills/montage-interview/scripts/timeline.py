"""Turn edit.json (story decisions) into work/timeline.json (every shot, frame-accurate).

Usage: python timeline.py <project_dir>

edit.json:
{
  "fps": 25,
  "segments": [
    {"type": "speech", "start": 812.4, "end": 821.0, "captions": true,
     "caption_layout": [["The data@812.7", "itself"], ["now can", "become the"]]},
    {"type": "clip", "path": "../brand/sting.mp4", "in": 0, "out": 7, "keep_level": true},
    {"type": "speech", "start": 500.0, "end": 590.0, "force_cam": null, "fade_in": 0.32}
  ],
  "lower_thirds": [{"segment": 2, "after": 1.0, "dur": 5, "name": "...", "title": "..."}],
  "word_fixes": {"misheard": "Correct"},
  "rules": {"max_shot": 30, "min_shot": 2.0, "min_turn": 2.0, "close_pattern": [20, 22, 19],
            "away_pattern": [7, 6.4, 4], "listener_every": 0},
  "fade_out": 0
}
Times in speech segments are master-audio seconds. caption_layout is optional hand-set
caption text: one token per transcribed word, "word@seconds" corrects that word's start.
listener_every: every Nth cutaway shows the listener, the others the wide; 0 means wide only.
"""
import itertools
import sys

from common import project_paths, read_json, src_time, write_json

CLOSE_PATTERN = [9.0, 11.5, 7.5, 12.5, 10.0]
AWAY_PATTERN = [4.0, 5.0, 3.5, 4.5]
LEAD_IN = 0.12


def best_gap(words, target, reach):
    """Latest clean place to cut near target: the widest pause between two words."""
    best, best_score = target, -1.0
    for a, b in zip(words, words[1:]):
        if a["e"] < target - reach or b["s"] > target + reach:
            continue
        gap = max(0.0, b["s"] - a["e"])
        score = gap - abs((a["e"] + b["s"]) / 2 - target) * 0.04
        if score > best_score:
            best, best_score = (a["e"] + b["s"]) / 2, score
    return best


def turns_in(words, start, end, role_of, min_turn):
    inside = [w for w in words if w["e"] > start and w["s"] < end]
    turns = []
    for spk, group in itertools.groupby(inside, key=lambda w: w["spk"]):
        group = list(group)
        turns.append({"role": role_of[spk], "s": group[0]["s"], "e": group[-1]["e"]})
    changed = True
    while changed and len(turns) > 1:
        changed = False
        for i, t in enumerate(turns):
            if t["e"] - t["s"] < min_turn:
                if i > 0:
                    turns[i - 1]["e"] = t["e"]
                else:
                    turns[i + 1]["s"] = t["s"]
                del turns[i]
                changed = True
                break
    merged = []
    for t in turns:
        if merged and merged[-1]["role"] == t["role"]:
            merged[-1]["e"] = t["e"]
        else:
            merged.append(dict(t))
    return merged


def covered(sync_entry, a, b):
    return sync_entry["offset"] + 0.5 <= a and b <= sync_entry["offset"] + sync_entry["duration"] - 0.5


def cover_jump_cut(shots, previous_cam, words, sync, rules):
    """A cut inside one person's speech on the same camera shows as a jump: open wider."""
    first = shots[0]
    if previous_cam != first["cam"] or first["cam"] == "wide" or "wide" not in sync:
        return shots  # no wide camera: keep the speaker rather than show the listener
    other = "host" if first["cam"] == "guest" else "guest"
    split = best_gap([w for w in words if first["s"] < w["e"] and w["s"] < first["e"]],
                     first["s"] + 3.5, 1.2)
    if split - first["s"] < rules["min_shot"] or first["e"] - split < rules["min_shot"]:
        split = first["e"]
    cam = "wide" if covered(sync["wide"], first["s"], split) else other
    opener = {"cam": cam, "s": first["s"], "e": split}
    if split == first["e"]:
        return [opener] + shots[1:]
    return [opener, {**first, "s": split}] + shots[1:]


def speech_shots(seg, words, sync, project, rules):
    start, end = seg["start"], seg["end"]
    if seg.get("shots"):  # hand-placed cameras: [["guest", 457.2], ["wide", 461.2], ...] until seg end
        marks = [t for _, t in seg["shots"]] + [end]
        return [{"cam": cam, "s": a, "e": b} for (cam, _), a, b in zip(seg["shots"], marks, marks[1:])]
    if seg.get("force_cam"):
        return [{"cam": seg["force_cam"], "s": start, "e": end}]
    role_of = project["speaker_map"]
    turns = turns_in(words, start, end, role_of, rules["min_turn"])
    if not turns:
        return [{"cam": "wide", "s": start, "e": end}]
    bounds = [start] + [max(t["s"] - LEAD_IN, start) for t in turns[1:]] + [end]
    close_cycle = itertools.cycle(rules.get("close_pattern", CLOSE_PATTERN))
    away_cycle = itertools.cycle(rules.get("away_pattern", AWAY_PATTERN))
    listener_every = rules.get("listener_every", 4)
    seg_words = [w for w in words if w["e"] > start and w["s"] < end]
    shots, away_count = [], 0
    for i, turn in enumerate(turns):
        a, b = bounds[i], bounds[i + 1]
        other = "host" if turn["role"] == "guest" else "guest"
        pos = probe = a
        while b - probe > rules["max_shot"]:
            p = best_gap(seg_words, probe + next(close_cycle), 2.0)
            q = best_gap(seg_words, p + next(away_cycle), 1.2)
            if q - p < rules["min_shot"] or b - q < rules["min_shot"]:
                break
            away_count += 1
            cam = other if listener_every and away_count % listener_every == 0 else "wide"
            if not covered(sync[cam], p, q):
                if rules.get("no_listener"):  # no wide here: stay on the speaker
                    probe = q
                    continue
                cam = other
            shots.append({"cam": turn["role"], "s": pos, "e": p})
            shots.append({"cam": cam, "s": p, "e": q})
            pos = probe = q
        shots.append({"cam": turn["role"], "s": pos, "e": b})
    # Hand-placed wide shots, for example over a short interjection: "wide_at": [[895.1, 899.0]].
    for lo, hi in seg.get("wide_at", []):
        kept = []
        for shot in shots:
            if shot["e"] <= lo or shot["s"] >= hi:
                kept.append(shot)
                continue
            if shot["s"] < lo:
                kept.append({**shot, "e": lo})
            kept.append({"cam": "wide", "s": max(lo, shot["s"]), "e": min(hi, shot["e"])})
            if shot["e"] > hi:
                kept.append({**shot, "s": hi})
        shots = kept
    # Absorb any shot too short to read as a deliberate cut.
    cleaned = []
    for shot in shots:
        if cleaned and (shot["e"] - shot["s"] < rules["min_shot"] or cleaned[-1]["cam"] == shot["cam"]):
            cleaned[-1]["e"] = shot["e"]
        else:
            cleaned.append(shot)
    # Hand-forced cameras, applied last so even a short shot is kept:
    # "cam_at": [["guest", 258.56, 259.95]] shows the guest over a short thank-you.
    for cam, lo, hi in seg.get("cam_at", []):
        kept = []
        for shot in cleaned:
            if shot["e"] <= lo or shot["s"] >= hi:
                kept.append(shot)
                continue
            if shot["s"] < lo:
                kept.append({**shot, "e": lo})
            kept.append({"cam": cam, "s": max(lo, shot["s"]), "e": min(hi, shot["e"])})
            if shot["e"] > hi:
                kept.append({**shot, "s": hi})
        cleaned = []
        for shot in kept:
            if cleaned and cleaned[-1]["cam"] == shot["cam"]:
                cleaned[-1]["e"] = shot["e"]
            else:
                cleaned.append(shot)
    return cleaned


def main():
    root, project_file, work = project_paths(sys.argv[1])
    project = read_json(project_file)
    sync = read_json(work / "sync.json")
    edit = read_json(root / "edit.json")
    words = read_json(work / "words.json")
    fps = edit.get("fps", 25)
    rules = {"max_shot": 14.0, "min_shot": 2.0, "min_turn": 1.5, **edit.get("rules", {})}

    video, audio, program_frame, seg_starts = [], [], 0, []
    for index, seg in enumerate(edit["segments"]):
        seg_starts.append(program_frame)
        if seg["type"] == "clip":
            frames = round((seg["out"] - seg["in"]) * fps)
            path = str((root / seg["path"]).resolve())
            # audio_lead: the clip's sound starts first, the previous shot holds for that long.
            lead = round(seg.get("audio_lead", 0) * fps)
            if lead:
                video[-1]["frames"] += lead
            video.append({"kind": "clip", "path": path, "in": round(seg["in"] + lead / fps, 4), "frames": frames - lead,
                          "program_frame": program_frame + lead, "cam": "clip", "seg": index})
            audio.append({"kind": "clip", "path": path, "in": seg["in"], "frames": frames,
                          "program_frame": program_frame, "keep_level": seg.get("keep_level", False),
                          "gain_db": seg.get("gain_db", 0.0)})
            program_frame += frames
            continue
        total = round((seg["end"] - seg["start"]) * fps)
        shots = speech_shots(seg, words, sync, project, rules)
        previous_cam = video[-1]["cam"] if video else None
        shots = cover_jump_cut(shots, previous_cam, words, sync, rules)
        marks = [0] + [round((s["s"] - seg["start"]) * fps) for s in shots[1:]] + [total]
        for shot, a, b in zip(shots, marks, marks[1:]):
            master_in = seg["start"] + a / fps
            video.append({"kind": "cam", "cam": shot["cam"], "path": project["sources"][shot["cam"]]["path"],
                          "master_in": round(master_in, 4),
                          "in": round(src_time(sync[shot["cam"]], master_in), 4), "frames": b - a,
                          "program_frame": program_frame + a, "seg": index})
        if seg.get("fade_in"):
            video[-len(shots)]["fade_in"] = seg["fade_in"]
        audio.append({"kind": "speech", "master_in": seg["start"], "frames": total,
                      "program_frame": program_frame})
        program_frame += total

    write_json(work / "timeline.json", {"fps": fps, "frames": program_frame, "video": video,
                                         "audio": audio, "seg_starts": seg_starts})
    lengths = [v["frames"] / fps for v in video if v["kind"] == "cam"]
    print(f"{program_frame / fps:.2f}s, {len(video)} shots, "
          f"cam shots {min(lengths):.1f}-{max(lengths):.1f}s")
    for v in video:
        print(f"  {v['program_frame'] / fps:7.2f}  {v['cam']:6s} {v['frames'] / fps:5.2f}s")


if __name__ == "__main__":
    main()
