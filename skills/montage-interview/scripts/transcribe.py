"""Word-level transcription of the audio master with faster-whisper.

Usage: python transcribe.py <project_dir> [--model small] [--language en]
Writes work/transcript.json (segments with words, times in master seconds)
and work/transcript.txt (one timed line per segment, for reading and editing).
"""
import argparse

from faster_whisper import WhisperModel

from common import load_audio, project_paths, read_json, write_json


def stamp(t):
    return f"{int(t // 60):02d}:{t % 60:05.2f}"


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("project_dir")
    parser.add_argument("--model", default="small")
    parser.add_argument("--language", default="en")
    args = parser.parse_args()
    root, project_file, work = project_paths(args.project_dir)
    project = read_json(project_file)

    model = WhisperModel(args.model, device="cpu", compute_type="int8", local_files_only=True)
    audio = load_audio(project["audio_master"], 16000)  # ffmpeg decode, independent of PyAV
    segments, info = model.transcribe(
        audio, language=args.language, word_timestamps=True, vad_filter=True,
        beam_size=5, condition_on_previous_text=False,
        vad_parameters={"min_silence_duration_ms": 400})
    out, lines = [], []
    for seg in segments:
        words = [{"w": w.word.strip(), "s": round(w.start, 3), "e": round(w.end, 3),
                  "p": round(w.probability, 3)} for w in (seg.words or [])]
        if not words:
            continue
        out.append({"s": round(seg.start, 3), "e": round(seg.end, 3),
                    "text": seg.text.strip(), "words": words})
        lines.append(f"[{stamp(seg.start)}-{stamp(seg.end)}] {seg.text.strip()}")
        print(lines[-1], flush=True)
    write_json(work / "transcript.json", {"language": info.language, "segments": out})
    (work / "transcript.txt").write_text("\n".join(lines), encoding="utf-8")
    print(f"done: {len(out)} segments")


if __name__ == "__main__":
    main()
