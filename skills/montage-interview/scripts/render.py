"""Render work/timeline.json to output/final.mp4 with captions, name titles and logo.

Usage: python render.py <project_dir>
Shots are encoded once and cached in work/shots, so re-renders only redo what changed.
Original rushes are only ever read.
"""
import hashlib
import random
import re
import sys

import numpy as np

from common import FFMPEG, load_audio, project_paths, read_json, run
from timeline import turns_in

LOUDNESS_TARGET = -17.0
CLIP_LOUDNESS = -18.0
PEAK_LIMIT = 0.76
SPEECH_LEVEL = -20.0  # each voice is brought to this mean level before the shared chain
# No spectral noise reduction: on a clean recording it removes the top of the voice.
SPEECH_CHAIN = ("highpass=f=70,"
                "agate=threshold=0.016:ratio=4:range=0.1:attack=10:release=250:knee=4,"
                "acompressor=threshold=-22dB:ratio=2.5:attack=8:release=140:knee=4:makeup=1,"
                "acompressor=threshold=-11dB:ratio=4:attack=1:release=60:knee=6:makeup=1,"
                "treble=g=0.8:f=3000")


def ass_time(seconds):
    cs = int(round(seconds * 100))
    return f"{cs // 360000}:{cs // 6000 % 60:02d}:{cs // 100 % 60:02d}.{cs % 100:02d}"


def group_words(words, max_chars=15, max_lines=4):
    """Split words into caption blocks of a few short centred lines."""
    blocks, lines, line = [], [], []
    def flush_line():
        nonlocal line
        if line:
            lines.append(line)
            line = []
    def flush_block():
        nonlocal lines
        flush_line()
        if lines:
            blocks.append(lines)
            lines = []
    for w in words:
        if line and len(" ".join(x["text"] for x in line)) + 1 + len(w["text"]) > max_chars:
            flush_line()
            if len(lines) >= max_lines:
                flush_block()
        line.append(w)
        if w["text"][-1] in ".!?":
            flush_block()
    flush_block()
    # Never leave one word alone on screen: pull in the word before it.
    for i in range(1, len(blocks)):
        if sum(len(l) for l in blocks[i]) == 1 and sum(len(l) for l in blocks[i - 1]) > 2:
            moved = blocks[i - 1][-1].pop()
            if not blocks[i - 1][-1]:
                blocks[i - 1].pop()
            blocks[i][0].insert(0, moved)
    return blocks


def apply_layout(layout, words, offset):
    """Hand-set caption blocks: one token per transcribed word, "word@seconds" corrects its start."""
    timed = iter(words)
    blocks = []
    for block in layout:
        lines = []
        for line in block:
            row = []
            for token in line.split():
                text, _, at = token.partition("@")
                word = next(timed)
                row.append({"text": text, "s": float(at) + offset if at else word["s"], "e": word["e"]})
            lines.append(row)
        blocks.append(lines)
    return blocks


def fix_word(text, fixes):
    bare = re.sub(r"[^\w'’-]", "", text).lower()
    for wrong, right in fixes.items():
        if bare == wrong.lower():
            return re.sub(r"[\w'’-]+", right, text, count=1)
    return text


def ass_font(font_file, ass_size):
    """PIL font whose metrics match libass at this ASS size (ASS sizes count ascent + descent)."""
    from PIL import ImageFont
    path = f"C:/Windows/Fonts/{font_file}"
    ascent, descent = ImageFont.truetype(path, 1000).getmetrics()
    return ImageFont.truetype(path, round(ass_size * 1000 / (ascent + descent)))


def rounded_rect(w, h, r):
    return (f"m {r} 0 l {w - r} 0 b {w} 0 {w} 0 {w} {r} l {w} {h - r} b {w} {h} {w} {h} {w - r} {h} "
            f"l {r} {h} b 0 {h} 0 {h} 0 {h - r} l 0 {r} b 0 0 0 0 {r} 0")


def box_caption_events(lines, active, start, end, style):
    """Centred lines with a rounded colour box behind the word being spoken."""
    font = ass_font(style["font_file"], style["size"])
    space = font.getlength(" ")
    top = style["center_y"] - (len(lines) - 1) * style["line_height"] / 2
    events = []
    for n, line in enumerate(lines):
        widths = [font.getlength(w["text"]) for w in line]
        x = style["center_x"] - (sum(widths) + space * (len(line) - 1)) / 2
        y = top + n * style["line_height"]
        for word, width in zip(line, widths):
            if word is active:
                pad, height = style["box_pad"], style["box_h"]
                shape = rounded_rect(int(width + 2 * pad), height, style["box_radius"])
                events.append(f"Dialogue: 0,{ass_time(start)},{ass_time(end)},Cap,,0,0,0,,"
                              f"{{\\an7\\pos({int(x - pad)},{int(y - height / 2)})\\p1\\bord0\\shad0"
                              f"\\1c{style['active_ass']}}}{shape}{{\\p0}}")
            events.append(f"Dialogue: 1,{ass_time(start)},{ass_time(end)},CapBox,,0,0,0,,"
                          f"{{\\an4\\pos({int(x)},{int(y)})}}{word['text']}")
            x += width + space
    return events


def scatter_events(text, style, x, y, at, end, font, spacing, spread, seed):
    """Letters fly in from scattered positions while fading, and leave the same way."""
    rng = random.Random(seed)
    fly, events = 420, []
    for i, char in enumerate(text):
        if char == " ":
            continue
        cx = int(x + font.getlength(text[:i]) + spacing * i)
        dx, dy = rng.randint(-spread // 3, spread // 3), rng.randint(-spread, spread)
        lag = rng.uniform(0, 0.14)
        in_at, hold_at, out_at = at + lag, at + lag + fly / 1000, end - fly / 1000 - lag
        leave_at = end - lag
        events.append(f"Dialogue: 1,{ass_time(in_at)},{ass_time(hold_at)},{style},,0,0,0,,"
                      f"{{\\move({cx + dx},{y + dy},{cx},{y},0,{fly})\\fad({fly},0)}}{char}")
        events.append(f"Dialogue: 1,{ass_time(hold_at)},{ass_time(out_at)},{style},,0,0,0,,"
                      f"{{\\pos({cx},{y})}}{char}")
        events.append(f"Dialogue: 1,{ass_time(out_at)},{ass_time(leave_at)},{style},,0,0,0,,"
                      f"{{\\move({cx},{y},{cx - dx},{y - dy},0,{fly})\\fad(0,{fly})}}{char}")
    return events


def build_capsule_events(title, at, brand):
    """Name capsule: letters build in one by one (scale + fade), the title fades in under them,
    hold, then everything leaves in reverse. xy is the centre of the name line."""
    cfg = brand.get("capsule", {})
    name_size, title_size = cfg.get("name_size", 78), cfg.get("title_size", 30)
    spacing, gap = cfg.get("title_spacing", 4), cfg.get("line_gap", 62)
    name_font = ass_font(cfg.get("name_font_file", "ariblk.ttf"), name_size)
    title_font = ass_font(cfg.get("title_font_file", "arial.ttf"), title_size)
    build, hold, leave = 600, int(title.get("hold", 4.0) * 1000), 500
    total = build + 300 + hold + leave
    end = at + total / 1000
    cx, cy = title["xy"]
    name = title["name"]
    x0 = cx - name_font.getlength(name) / 2
    letters = [i for i, ch in enumerate(name) if ch != " "]
    events = []
    step_in = (build - 250) / max(len(letters) - 1, 1)
    out_start = build + 300 + hold
    step_out = (leave - 200) / max(len(letters) - 1, 1)
    for k, i in enumerate(letters):
        ch = name[i]
        x = x0 + name_font.getlength(name[:i]) + name_font.getlength(ch) / 2
        t_in = int(k * step_in)
        t_out = int(out_start + (len(letters) - 1 - k) * step_out)
        events.append(
            f"Dialogue: 2,{ass_time(at)},{ass_time(end)},CapName,,0,0,0,,"
            f"{{\\an5\\pos({int(x)},{int(cy)})\\alpha&HFF&\\fscx160\\fscy160"
            f"\\t({t_in},{t_in + 250},\\alpha&H00&\\fscx100\\fscy100)"
            f"\\t({t_out},{t_out + 200},\\alpha&HFF&\\fscx160\\fscy160)}}{ch}")
    t_title = build
    events.append(
        f"Dialogue: 2,{ass_time(at)},{ass_time(end)},CapTitle,,0,0,0,,"
        f"{{\\an5\\pos({int(cx)},{int(cy + gap)})\\alpha&HFF&"
        f"\\t({t_title},{t_title + 300},\\alpha&H00&)"
        f"\\t({out_start},{out_start + 200},\\alpha&HFF&)}}{title['title']}")
    return events


def build_ass(path, edit, timeline, words, brand):
    fps = timeline["fps"]
    style = brand["captions"]
    variants = brand.get("caption_styles", {})
    extra_styles = ""
    if "box" in variants:
        v = variants["box"]
        extra_styles += (f"Style: CapBox,{v['font']},{v['size']},&H00FFFFFF,&H00FFFFFF,&H00000000,&H90000000,"
                         f"{-1 if v.get('bold') else 0},0,0,0,100,100,0,0,1,{v.get('outline', 0)},2,4,0,0,0,1\n")
    if "stack" in variants:
        v = variants["stack"]
        extra_styles += (f"Style: CapStack,{v['font']},{v['size']},&H00FFFFFF,&H00FFFFFF,&H00000000,&H90000000,"
                         f"{-1 if v.get('bold') else 0},0,0,0,100,100,0,0,1,2,3,5,0,0,0,1\n")
    head = f"""[Script Info]
ScriptType: v4.00+
PlayResX: 1920
PlayResY: 1080
WrapStyle: 2
ScaledBorderAndShadow: yes

[V4+ Styles]
Format: Name, Fontname, Fontsize, PrimaryColour, SecondaryColour, OutlineColour, BackColour, Bold, Italic, Underline, StrikeOut, ScaleX, ScaleY, Spacing, Angle, BorderStyle, Outline, Shadow, Alignment, MarginL, MarginR, MarginV, Encoding
Style: Cap,{style['font']},{style['size']},&H00FFFFFF,&H00FFFFFF,&H00000000,&H90000000,-1,{-1 if style.get('italic') else 0},0,0,100,100,1,0,1,2,2,5,0,0,0,1
Style: Name,{brand['title_font']},150,{brand['green_ass']},&H00FFFFFF,&H00000000,&H90000000,0,0,0,0,100,100,0,0,1,0,3,7,0,0,0,1
Style: Title,{style['font']},52,&H00FFFFFF,&H00FFFFFF,&H00000000,&H90000000,0,0,0,0,100,100,6,0,1,0,2,7,0,0,0,1
Style: CapName,{brand.get('capsule', {}).get('name_font', 'Arial Black')},{brand.get('capsule', {}).get('name_size', 78)},&H005FE739,&H005FE739,&H40000000,&H80000000,0,0,0,0,100,100,0,0,1,1.5,2,5,0,0,0,1
Style: CapTitle,{brand.get('capsule', {}).get('title_font', 'Arial')},{brand.get('capsule', {}).get('title_size', 30)},&H00FFFFFF,&H00FFFFFF,&H00000000,&H80000000,0,0,0,0,100,100,{brand.get('capsule', {}).get('title_spacing', 4)},0,1,1,2,5,0,0,0,1
{extra_styles}
[Events]
Format: Layer, Start, End, Style, Name, MarginL, MarginR, MarginV, Effect, Text
"""
    events = []
    fixes = edit.get("word_fixes", {})
    for index, seg in enumerate(edit["segments"]):
        if not seg.get("captions"):
            continue
        offset = timeline["seg_starts"][index] / fps - seg["start"]
        inside = [{"text": fix_word(w["w"], fixes), "s": max(w["s"], seg["start"]) + offset,
                   "e": min(w["e"], seg["end"]) + offset}
                  for w in words if seg["start"] <= (w["s"] + w["e"]) / 2 <= seg["end"]]
        blocks = (apply_layout(seg["caption_layout"], inside, offset) if seg.get("caption_layout")
                  else group_words(inside))
        variant = seg.get("caption_style")
        cap = variants[variant] if variant else style
        cap_style = "CapStack" if variant == "stack" else "Cap"
        for b, lines in enumerate(blocks):
            flat = [w for line in lines for w in line]
            block_end = (blocks[b + 1][0][0]["s"] if b + 1 < len(blocks) else flat[-1]["e"] + 0.25)
            for i, active in enumerate(flat):
                start = active["s"] if i else flat[0]["s"]
                end = flat[i + 1]["s"] if i + 1 < len(flat) else block_end
                if variant == "box":
                    events.extend(box_caption_events(lines, active, start, end, cap))
                    continue
                top = cap["center_y"] - (len(lines) - 1) * cap["line_height"] / 2
                for n, line in enumerate(lines):
                    parts = []
                    for w in line:
                        parts.append("{\\c%s}%s{\\c&HFFFFFF&}" % (cap["active_ass"], w["text"])
                                     if w is active else w["text"])
                    text = " ".join(parts)
                    y = int(top + n * cap["line_height"])
                    events.append(f"Dialogue: 0,{ass_time(start)},{ass_time(end)},{cap_style},,0,0,0,,"
                                  f"{{\\pos({cap['center_x']},{y})}}{text}")
    for title in edit.get("lower_thirds", []):
        at = timeline["seg_starts"][title["segment"]] / fps + title.get("after", 1.0)
        end = at + title.get("dur", 5.0)
        x, y = title.get("xy", brand["lower_third_xy"])
        if title.get("anim") == "build":
            events.extend(build_capsule_events(title, at, brand))
            continue
        if title.get("anim") == "scatter":
            name_font = ass_font(brand.get("title_font_file", "ariblk.ttf"), 150)
            events.extend(scatter_events(title["name"], "Name", x, y, at, end, name_font, 0, 110, title["name"]))
            events.extend(scatter_events(title["title"], "Title", x + 60, y + 154, at + 0.1, end, ass_font("arial.ttf", 52),
                                         6, 40, title["title"]))
            continue
        def wipe(left, top, height):
            return (f"\\clip({left},{top},{left},{top + height})"
                    f"\\t(0,500,\\clip({left},{top},{left + 1000},{top + height}))\\fad(0,300)")
        events.append(f"Dialogue: 1,{ass_time(at)},{ass_time(end)},Name,,0,0,0,,"
                      f"{{\\pos({x},{y}){wipe(x - 10, y - 10, 190)}}}{title['name']}")
        events.append(f"Dialogue: 1,{ass_time(at)},{ass_time(end)},Title,,0,0,0,,"
                      f"{{\\pos({x + 60},{y + 154}){wipe(x + 50, y + 144, 90)}}}{title['title']}")
    path.write_text(head + "\n".join(events) + "\n", encoding="utf-8")


def encode_shot(shot, fps, grades, cache):
    grade = grades.get(shot["cam"], "")
    chain = [f"fps={fps}", "scale=1920:1080:flags=lanczos", "format=yuv420p"]
    if grade:
        chain.insert(1, grade)  # crop before scaling, so every shot comes out at 1920x1080
    if shot.get("fade_in"):
        chain.insert(-1, f"fade=t=in:st=0:d={shot['fade_in']}")
    vf = ",".join(chain)
    key = hashlib.sha1(f"{shot['path']}|{shot['in']}|{shot['frames']}|{vf}".encode()).hexdigest()[:16]
    out = cache / f"{key}.mp4"
    if not out.exists():
        temp = cache / f"{key}.tmp.mp4"
        run([FFMPEG, "-y", "-v", "error", "-nostdin", "-ss", f"{shot['in']:.4f}", "-i", shot["path"],
             "-map", "0:v:0", "-an", "-vf", vf, "-frames:v", str(shot["frames"]),
             "-c:v", "libx264", "-preset", "veryfast", "-crf", "14", "-r", str(fps),
             "-video_track_timescale", "12800", str(temp)])
        temp.replace(out)
    return out


def measure_lufs(path):
    log = run([FFMPEG, "-hide_banner", "-nostats", "-nostdin", "-i", str(path), "-af", "ebur128",
               "-f", "null", "-"]).stderr.decode("utf-8", "replace")
    return float(re.findall(r"I:\s+(-?[\d.]+) LUFS", log)[-1])


def speaker_gains(words, project):
    """dB per role that brings each voice to SPEECH_LEVEL, measured over that person's words."""
    sr = 16000
    audio = load_audio(project["audio_master"], sr)
    power = {}
    for w in words:
        a, b = int(w["s"] * sr), int(w["e"] * sr)
        if b - a >= 0.08 * sr and b <= len(audio):
            power.setdefault(project["speaker_map"][w["spk"]], []).append(float(np.mean(audio[a:b] ** 2)))
    return {role: SPEECH_LEVEL - 10 * np.log10(np.mean(values)) for role, values in power.items()}


def level_speakers(audio, start, sr, words, project, gains):
    """Apply each speaker's gain over their turns, ramped between words."""
    seconds = len(audio) / sr
    turns = turns_in(words, start, start + seconds, project["speaker_map"], 0.8)
    if not turns:
        return audio * 10 ** (np.mean(list(gains.values())) / 20)
    db = np.zeros(len(audio), dtype=np.float32)
    edges = [0] + [int(((a["e"] + b["s"]) / 2 - start) * sr) for a, b in zip(turns, turns[1:])] + [len(audio)]
    for turn, a, b in zip(turns, edges, edges[1:]):
        db[a:b] = gains[turn["role"]]
    ramp = int(0.03 * sr)
    for edge, left, right in zip(edges[1:-1], turns, turns[1:]):
        lo, hi = max(edge - ramp, 0), min(edge + ramp, len(audio))
        db[lo:hi] = np.linspace(gains[left["role"]], gains[right["role"]], hi - lo)
    return audio * np.power(10.0, db / 20.0, dtype=np.float32)


def build_audio(timeline, project, work, words):
    fps = timeline["fps"]
    pieces = work / "audio"
    pieces.mkdir(exist_ok=True)
    made = []
    gains = speaker_gains(words, project)
    print("speaker gains", {role: round(float(g), 1) for role, g in gains.items()})
    for i, part in enumerate(timeline["audio"]):
        seconds = part["frames"] / fps
        out = pieces / f"p{i:03d}.wav"
        fade = f"afade=t=in:d=0.01,afade=t=out:st={max(seconds - 0.01, 0):.3f}:d=0.01"
        tail = f"aresample=48000,atrim=end={seconds:.4f},{fade},aformat=channel_layouts=stereo"
        if part["kind"] == "speech":
            sr = 48000
            audio = load_audio(project["audio_master"], sr, part["master_in"], seconds + 0.5)
            raw = out.with_suffix(".raw")
            level_speakers(audio, part["master_in"], sr, words, project, gains).astype(np.float32).tofile(raw)
            run([FFMPEG, "-y", "-v", "error", "-nostdin", "-f", "f32le", "-ar", str(sr), "-ac", "1", "-i", str(raw),
                 "-af", f"{SPEECH_CHAIN},{tail}", "-c:a", "pcm_s24le", str(out)])
            raw.unlink()
        else:
            run([FFMPEG, "-y", "-v", "error", "-nostdin", "-ss", f"{part['in']:.4f}", "-t", f"{seconds + 0.5:.4f}",
                 "-i", part["path"], "-vn", "-af", tail, "-c:a", "pcm_s24le", str(out)])
        made.append((part, out))

    def concat(files, target):
        listing = target.with_suffix(".txt")
        listing.write_text("".join(f"file '{f.name}'\n" for f in files), encoding="utf-8")
        run([FFMPEG, "-y", "-v", "error", "-nostdin", "-f", "concat", "-safe", "0", "-i", listing.name,
             "-c", "copy", target.name], cwd=target.parent)

    speech = [f for part, f in made if part["kind"] == "speech"]
    joined = pieces / "speech_all.wav"
    concat(speech, joined)
    speech_gain = LOUDNESS_TARGET - measure_lufs(joined)
    print(f"speech gain {speech_gain:+.1f} dB")
    final = []
    for part, f in made:
        if part["kind"] == "speech":
            gain = speech_gain
        else:
            gain = part.get("gain_db", 0.0) if part.get("keep_level") else CLIP_LOUDNESS - measure_lufs(f)
        out = f.with_name(f.stem + "_g.wav")
        limiter = f"alimiter=limit={PEAK_LIMIT}:attack=2:release=50:level=disabled"
        run([FFMPEG, "-y", "-v", "error", "-nostdin", "-i", str(f), "-af",
             f"volume={gain:.2f}dB,{limiter},{limiter}", "-ar", "48000", "-c:a", "pcm_s24le", str(out)])
        final.append(out)
    mix = pieces / "program.wav"
    concat(final, mix)
    return mix


def main():
    root, project_file, work = project_paths(sys.argv[1])
    project = read_json(project_file)
    edit = read_json(root / "edit.json")
    timeline = read_json(work / "timeline.json")
    words = read_json(work / "words.json")
    brand = read_json((root / project["brand"]).resolve())
    brand_dir = (root / project["brand"]).resolve().parent
    fps = timeline["fps"]
    (root / "output").mkdir(exist_ok=True)
    cache = work / "shots"
    cache.mkdir(exist_ok=True)
    grades = {name: src.get("grade", "") for name, src in project["sources"].items()}

    files = []
    for i, shot in enumerate(timeline["video"]):
        files.append(encode_shot(shot, fps, grades, cache))
        print(f"shot {i + 1}/{len(timeline['video'])}", flush=True)
    listing = work / "shots.txt"
    listing.write_text("".join(f"file 'shots/{f.name}'\n" for f in files), encoding="utf-8")
    run([FFMPEG, "-y", "-v", "error", "-nostdin", "-f", "concat", "-safe", "0", "-i", "shots.txt",
         "-c", "copy", "video_base.mp4"], cwd=work)

    mix = build_audio(timeline, project, work, words)
    build_ass(work / "overlay.ass", edit, timeline, words, brand)

    clips = [v for v in timeline["video"] if v["kind"] == "clip"]
    hide = "+".join(f"between(t,{c['program_frame'] / fps:.3f},{(c['program_frame'] + c['frames']) / fps:.3f})"
                    for c in clips)
    enable = f":enable='not({hide})'" if hide and not brand.get("bug_on_clips") else ""
    x, y = brand["bug_xy"]
    total = timeline["frames"] / fps
    fade_out = edit.get("fade_out", 0)
    v_fade, a_fade = "", "anull"
    if fade_out:
        v_fade = f",fade=t=out:st={total - fade_out:.3f}:d={fade_out}"
        a_fade = f"afade=t=out:st={total - fade_out:.3f}:d={fade_out}"
    bug = (brand_dir / brand["bug"]).as_posix()
    # Timed overlays, such as the Subscribe button: {"path", "at", "xy"} in edit.json, in program seconds.
    overlay_inputs, overlay_chain, last = [], "", "v2"
    for i, item in enumerate(edit.get("overlays", [])):
        overlay_inputs += ["-i", str((root / item["path"]).resolve())]
        ox, oy = item["xy"]
        overlay_chain += (f"[{i + 3}:v]setpts=PTS+{item['at']:.3f}/TB[o{i}];"
                          f"[{last}][o{i}]overlay={ox}:{oy}:eof_action=pass[l{i}];")
        last = f"l{i}"
    complex_filter = (f"[0:v][2:v]overlay={x}:{y}{enable}[v1];"
                      f"[v1]ass=overlay.ass:fontsdir=C\\\\:/Windows/Fonts{v_fade}[v2];"
                      f"{overlay_chain}[{last}]format=yuv420p[v];"
                      f"[1:a]{a_fade}[a]")
    run([FFMPEG, "-y", "-v", "error", "-nostdin", "-i", "video_base.mp4", "-i", "audio/program.wav",
         "-loop", "1", "-framerate", str(fps), "-i", bug, *overlay_inputs, "-filter_complex", complex_filter,
         "-map", "[v]", "-map", "[a]", "-t", f"{total:.3f}", "-c:v", "libx264", "-preset", "medium",
         "-crf", "18", "-c:a", "aac", "-b:a", "256k", "-movflags", "+faststart",
         str(root / "output" / "final.mp4")], cwd=work)
    print("rendered", root / "output" / "final.mp4")


if __name__ == "__main__":
    main()
