#!/usr/bin/env python3
"""Optional local printer for trusted, self-contained RGB and stereo renderers."""
import argparse
import hashlib
import json
import math
import os
import re
import shutil
import subprocess as sp
import sys
from concurrent.futures import ThreadPoolExecutor
from fractions import Fraction
from pathlib import Path
from tempfile import TemporaryDirectory


def need(test, message):
    if not test:
        raise ValueError(message)


def digest(path):
    with path.open("rb") as f:
        return hashlib.file_digest(f, "sha256").hexdigest()


def read_json(path):
    return json.loads(path.read_text(encoding="utf-8"))


def media(path):
    data = sp.check_output(["ffprobe", "-v", "error", "-show_streams", "-of", "json", path])
    return json.loads(data)["streams"]


def check(path, size, rate, count, sound, full=False):
    streams = media(path)
    need(len(streams) == 1 + sound, "Unexpected stream count")
    v = streams[0]
    need(v["codec_name"] == "h264" and v["pix_fmt"] == "yuv420p"
         and (v["width"], v["height"]) == size, "Picture format or dimensions differ from the cut")
    need(v.get("color_range") == "tv" and all(v.get(k) == "bt709" for k in
         ("color_space","color_primaries","color_transfer")), "Expected limited-range Rec. 709 video")
    need(int(v["nb_frames"]) == count and Fraction(v["avg_frame_rate"]) == rate
         and Fraction(v["start_time"]) == 0 and abs(Fraction(v["duration"]) - count/rate) < .0001,
         "Check picture timing and frame count")
    if sound:
        a = streams[1]
        need(a["codec_name"] == "aac" and int(a["sample_rate"]) == 48000 and a["channels"] == 2
             and Fraction(a["start_time"]) == 0 and abs(Fraction(a["duration"])-count/rate) <= 1024/48000,
             "Check stereo track, start and duration")
    if not full:
        return
    pts = sp.check_output(["ffprobe", "-v", "error", "-select_streams", "v:0", "-show_entries",
                           "packet=pts", "-of", "csv=p=0", path], text=True)
    times = sorted(int(line.split(",")[0]) for line in pts.splitlines() if line.strip())
    tick = Fraction(v["time_base"])
    need(len(times) == count and all(t*tick == i/rate for i,t in enumerate(times)),
         "Missing, duplicate or irregular presentation timestamp")
    # Decode every frame. Flags are prompts to screen a time range, not editorial verdicts.
    cmd = ["ffmpeg", "-nostdin", "-hide_banner", "-nostats", "-xerror", "-threads", "2",
           "-i", path, "-filter_threads", "1", "-vf",
           "blackdetect=d=0:pix_th=0.03:pic_th=0.985,freezedetect=n=-58dB:d=0.5"]
    if sound:
        cmd += ["-af", "ebur128=peak=true:framelog=verbose,"
                "pan=3c|c0=c0|c1=c1|c2=0.5*c0+0.5*c1,"
                "astats=measure_overall=none:measure_perchannel=RMS_level"]
    r = sp.run(cmd+["-f", "null", "-"], stderr=sp.PIPE, text=True)
    need(r.returncode == 0, r.stderr[-1200:])
    for s in r.stderr.splitlines():
        if re.search(r"black_start:|freeze_(start|duration|end):|I:\s+\S+ LUFS|Peak:\s+\S+ dBFS", s):
            print(s.strip())
    if sound:
        levels = [float(x) for x in re.findall(r"RMS level dB:\s+(-?[\d.]+|-inf)", r.stderr)]
        if len(levels) == 3:
            left, right, mono = levels
            print(f"Whole-track RMS in dBFS · L {left:.1f} / R {right:.1f} / mono {mono:.1f}")
            if mono < max(left, right)-10:
                print("Review mono playback for cancellation. Check individual cues as well.")
        else:
            print("Mono level unavailable. Check the downmix separately.")
    print(f"Decoded {count} frames at {rate} fps, {float(count/rate):.6f} s, "
          f"{'stereo' if sound else 'silent'}\nSHA-256 {digest(path)}")


def pump(exe, params, env, expected, ff):
    """Check both processes and require exactly the advertised uncompressed bytes."""
    with sp.Popen([exe, *map(str, params)], cwd=exe.parent, env=env, stdin=sp.DEVNULL,
                  stdout=sp.PIPE) as source, sp.Popen(ff, stdin=sp.PIPE) as dest:
        try:
            total = 0
            while data := source.stdout.read(1024*1024):
                total += len(data)
                need(total <= expected, f"{exe} wrote excess bytes. Check headers and stdout logs")
                dest.stdin.write(data)
            dest.stdin.close()
            need(source.wait() == 0, f"{exe} failed")
            need(total == expected, f"{exe} wrote {total} of {expected} bytes")
            need(dest.wait() == 0, "Encoding failed")
        except BaseException:
            for p in (source, dest):
                if p.poll() is None:
                    p.kill()
            raise


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("cut", type=Path)
    ap.add_argument("out", type=Path, help="A new .mp4 filename, or an existing print with --verify")
    ap.add_argument("--width", type=int, help="Override width, preserving the aspect")
    ap.add_argument("--jobs", type=int, default=1, help="Concurrent shots")
    ap.add_argument("--crf", type=float, default=16.5)
    ap.add_argument("--verify", action="store_true", help="Only check the finished file")
    o = ap.parse_args()
    root = o.cut.resolve().parent
    cut = read_json(o.cut)
    need(not set(cut)-{"title", "fps", "size", "shots", "audio_unit", "inputs"},
         "Unsupported cut keys. Use the project's own printer for layers, grading or custom formats")
    rate = Fraction(str(cut["fps"]))
    w,h = cut["size"]
    need(all(type(a) is int and a > 0 and a%2 == 0 for a in [w,h]), "Use positive even dimensions")
    if o.width is not None:
        need(o.width >= 2 and o.width%2 == 0, "Use a positive even width")
        w,h = o.width, max(2,2*round(Fraction(h*o.width,2*w)))
    need(0 < rate <= 1000 and rate.numerator <= 1000000, "Use a positive integer or rational fps")
    need(o.jobs > 0 and 0 <= o.crf <= 51, "Invalid job count or CRF")
    shots = cut["shots"]
    need(isinstance(shots,list) and shots, "No shots")
    starts, count = [], 0
    rows = []
    for s in shots:
        need(not set(s)-{"id", "unit", "shot", "frames", "start", "total", "inputs"},
             "Unsupported shot keys. Do not drop custom passes")
        n, start, total = s["frames"], s.get("start",0), s.get("total",s["frames"])
        need(all(type(k) is int for k in [n,start,total]) and n>0 and 0<=start<=total-n, f"Bad trim {s}")
        need(isinstance(s["shot"],str) and s["shot"], "Missing shot name")
        starts.append(count)
        rows.append((s, [s["shot"],w,h,total,start,n]))
        count += n
    sound = "audio_unit" in cut
    out = o.out.absolute()
    if o.verify:
        return check(out,(w,h),rate,count,sound,True)
    need(out.suffix.lower()==".mp4" and not os.path.lexists(out), "Choose a new .mp4 filename")
    out.parent.mkdir(parents=True,exist_ok=True)

    def local(name):
        f = (root/name).resolve()
        need(f.is_relative_to(root) and f.is_file(), f"Missing or nonlocal input {name}")
        return f

    def binary(unit):
        return local(Path(unit)/"render")

    cache = root/".film-cache"
    need(not cache.is_symlink(), "Cache must be a local directory")
    cache.mkdir(exist_ok=True)
    rate_str = str(rate)
    clocks = str(rate.numerator*math.ceil(48000/rate.numerator))
    ff = ["ffmpeg","-nostdin","-hide_banner","-loglevel","error","-xerror","-n"]
    enc = ["-f","rawvideo","-pixel_format","rgb24","-s",f"{w}x{h}","-framerate",rate_str,
           "-i","pipe:0","-an","-filter_threads","1","-vf",
           "scale=in_range=full:out_range=tv:out_color_matrix=bt709:flags=lanczos+accurate_rnd,format=yuv420p,"
           "setparams=range=limited:color_primaries=bt709:color_trc=bt709:colorspace=bt709",
           "-color_range","tv","-colorspace","bt709","-color_primaries","bt709","-color_trc","bt709",
           "-c:v","libx264","-threads","2","-preset","medium","-bf","0","-crf",str(o.crf),
           "-movie_timescale",clocks,"-video_track_timescale",clocks]
    version = sp.check_output(["ffmpeg","-version"]).splitlines()[0].decode()
    env = dict(os.environ, FILM_FPS=rate_str)

    def recipe(row):
        s,argv = row
        deps = [*cut.get("inputs",[]),*s.get("inputs",[])]
        key = [s["unit"],digest(binary(s["unit"])),argv,enc,version,
               [(p,digest(local(p))) for p in deps]]
        return hashlib.sha256(json.dumps(key,sort_keys=True).encode()).hexdigest()

    keys = [recipe(row) for row in rows]
    def expose(item):
        key,(s,argv) = item
        p,receipt = cache/(key+".mp4"),cache/(key+".sha256")
        if p.is_file() and receipt.is_file() and digest(p)==receipt.read_text().strip():
            print("Reusing",s["shot"],flush=True)
            return
        print("Rendering",s["shot"],argv[4],"+",argv[5],flush=True)
        with TemporaryDirectory(dir=cache) as tmp:
            clip = Path(tmp)/"clip.mp4"
            pump(binary(s["unit"]),argv,env,w*h*3*s["frames"],ff+enc+[clip])
            check(clip,(w,h),rate,s["frames"],False)
            need(recipe((s,argv))==key, "Source changed during exposure")
            stamp = Path(tmp)/"stamp"
            stamp.write_text(digest(clip))
            clip.replace(p)
            stamp.replace(receipt)
    with ThreadPoolExecutor(max_workers=o.jobs) as pool:
        list(pool.map(expose,dict(zip(keys,rows)).items()))
    need(read_json(o.cut)==cut and [recipe(r) for r in rows]==keys, "Cut or renderer changed. Rerun")
    tracks = [cache/(key+".mp4") for key in keys]
    for key,p in zip(keys,tracks):
        need(digest(p)==(cache/(key+".sha256")).read_text().strip(), f"Damaged clip {p}")
    need(shutil.disk_usage(out.parent).free > sum(p.stat().st_size for p in tracks)+count/rate*64000,
         "Free space for the assembled print, then rerun")
    with TemporaryDirectory(dir=out.parent) as folder, TemporaryDirectory(dir=cache) as tmp:
        # Durations are consecutive differences of cumulative boundaries. Never sum rounded durations.
        edit = Path(tmp)/"cut.ffconcat"
        us = [round(i*1000000/rate) for i in starts+[count]]
        edit.write_text("ffconcat version 1.0\n"+"".join(
            f"file '../{p.name}'\nduration {(b-a)/1e6:.6f}\n" for p,a,b in zip(tracks,us,us[1:])))
        movie = Path(folder)/"movie.mp4"
        prefix = ff+["-f","concat","-safe","0","-i",edit]
        tail = ["-c:v","copy","-video_track_timescale",clocks,"-movie_timescale",clocks,
                "-movflags","+faststart",movie]
        if sound:
            samples = round(count*48000/rate)
            cmd = prefix+["-f","f32le","-ar","48000","-ac","2","-i","pipe:0",
                          "-map","0:v:0","-map","1:a:0","-c:a","aac","-b:a","256k"]+tail
            pump(binary(cut["audio_unit"]),[f"{float(count/rate):.12f}"],
                 dict(env,FILM_SAMPLES=str(samples)),8*samples,cmd)
        else:
            sp.run(prefix+["-map","0:v:0","-an"]+tail,check=True)
        check(movie,(w,h),rate,count,sound,True)
        # The temporary output shares the destination filesystem. Even a concurrent
        # producer cannot silently replace an existing delivery.
        os.link(movie,out)
        print(out)


if __name__ == "__main__":
    try:
        main()
    except (OSError, KeyError, TypeError, ValueError, sp.CalledProcessError) as e:
        sys.exit(f"Print stopped. {e}")
