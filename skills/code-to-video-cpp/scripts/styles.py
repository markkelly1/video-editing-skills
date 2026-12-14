#!/usr/bin/env python3
"""Look up a few moving C++ styles, inspect one, or extract its build into a new directory."""

import argparse
import base64
import contextlib
import hashlib
import io
import json
import math
import os
from pathlib import Path, PurePosixPath
import re
import shutil
import sqlite3
import sys
import tempfile
import unicodedata
import zipfile

BASE = Path(__file__).resolve().parents[1]
LIBRARY = BASE / "library"
SPLIT = (LIBRARY / "index.sqlite").is_file()
DB = LIBRARY / "index.sqlite" if SPLIT else BASE / "references" / "style-atlas.sqlite"
FIELDS = ("collection", "family", "mood", "scale", "camera", "light", "movement", "colour")
SKIP = set(
    (
        "i im am id we want something like make me make give can you in this that show find scene movie video film clip how the it a an to or and as with by about this these is are use using take would could should look feels feeling has makes about makes need feel kind please why really an show like where over into kind give style need its in of each from create build render rendering rendered do should there look looking looks my their style styles very just some 3d please for on pretty more kind really all"
    ).split()
)
SKIP.update(
    "wanting lets get had see then put us allow your anyone whose themselves until our than come so such them now go when not whole thing if every especially only".split()
)


def simple(s):
    text = unicodedata.normalize("NFKD", s.lower())
    text = "".join(c for c in text if unicodedata.category(c) != "Mn")
    text = re.sub(r"['’]", "", text)
    text = re.sub("play[ -]+doh", "playdoh", text)
    text = re.sub("play[ -]+dough", "playdough", text)
    text = re.sub("stop[ -]+motion", "stopmotion", text)
    text = re.sub("close[ -]+up", "closeup", text)
    text = re.sub("time[ -]+lapse", "timelapse", text)
    text = re.sub(r"sumi[ -]+e\b", "sumie", text)
    return re.sub(r"[^a-z0-9]+", " ", text).strip()


def tokens(s):
    return [v for v in simple(s).split() if v not in SKIP and len(v) > 1]


def connect():
    if not DB.is_file():
        raise SystemExit(
            "Keep the entire code-to-video-cpp folder together, including library/index.sqlite."
        )
    c = sqlite3.connect(DB.as_uri() + "?mode=ro&immutable=1", uri=True)
    c.row_factory = sqlite3.Row
    c.execute("PRAGMA query_only=ON")
    return c


def identify(c, key, fail=True):
    key = key.strip()
    # Accept the identifier from a copied recipe or the fragment of a viewer link.
    # No request is made to the URL.
    if "#" in key and re.search(r"#(?:examples/)?[0-9]{1,3}[a-d]?$", key, re.I):
        key = key.rpartition("#")[-1].split("/")[-1]
    hit = re.fullmatch(r"(?:style\s*)?#?\s*(\d{1,3})", key, re.I)
    if hit:
        rec = c.execute("SELECT n FROM look WHERE n=?", (int(hit[1]),)).fetchone()
    elif re.fullmatch(r"\d{2,3}[a-d]", key, re.I):
        rec = c.execute("SELECT n FROM look WHERE id=?", (key.lower(),)).fetchone()
    else:
        rec = c.execute("SELECT n FROM look WHERE normal=?", (simple(key),)).fetchone()
    if rec:
        return rec["n"]
    if key:
        candidates = c.execute(
            "SELECT n FROM lookup WHERE phrase=? LIMIT 2", (simple(key),)
        ).fetchall()
        if len(candidates) == 1:
            return candidates[0]["n"]
    if fail:
        raise SystemExit(
            "No exact style matched. Try find with two or three material, light, subject or movement words."
        )


def expand(c, word):
    variants = {word: 1}
    if word.endswith("s") and len(word) > 3:
        variants[word[:-1]] = 0.91
    else:
        variants[word + "s"] = 0.91
    if len(word) >= 3:
        for row in c.execute(
            "SELECT word FROM vocab WHERE word>=? AND word<? ORDER BY df DESC,word LIMIT 26",
            (word, word + "~"),
        ):
            variants.setdefault(row[0], 0.72)
    for row in c.execute("SELECT variant FROM alias WHERE word=?", (word,)):
        variants.setdefault(row[0], 0.5)
    return variants


def ngrams(rows):
    return ",".join("?" for _ in rows)


def one_edit(a, b):
    """One missing, added, substituted or adjacent transposed character."""
    if len(a) > len(b):
        a, b = b, a
    if len(b) - len(a) > 1:
        return False
    i = 0
    while i < len(a) and a[i] == b[i]:
        i += 1
    if len(a) < len(b):
        return a[i:] == b[i + 1 :]
    if i == len(a):
        return False
    return a[i + 1 :] == b[i + 1 :] or (
        i + 1 < len(a) and a[i] == b[i + 1] and a[i + 1] == b[i] and a[i + 2 :] == b[i + 2 :]
    )


def near_names(c, text):
    """Suggest at most two names in find. Never auto-select source or files."""
    size = len(text)
    if not 5 <= size <= 80:
        return ()
    if c.execute(
        "SELECT 1 FROM vocab WHERE word=? UNION ALL SELECT 1 FROM alias WHERE word=? UNION ALL SELECT 1 FROM phrase WHERE phrase=? LIMIT 1",
        (text,) * 3,
    ).fetchone():
        return ()
    compact = text.replace(" ", "")
    exact = set()
    near = set()
    for name, num in c.execute(
        "SELECT phrase,n FROM phrase WHERE weight>=70 AND length(phrase) BETWEEN ? AND ?",
        (len(compact) - 1, size + 9),
    ):
        tight = name.replace(" ", "")
        if tight == compact:
            exact.add(num)
        elif one_edit(name, text) or one_edit(tight, compact):
            near.add(num)
    hits = exact or near
    return hits if len(hits) <= 2 else ()


def rank(c, query, n):
    count = c.execute("SELECT COUNT(*) FROM look").fetchone()[0]
    terms = list(dict.fromkeys(tokens(query)))[:40]
    totals = {}
    parts = {}
    for pos, word in enumerate(terms):
        variants = expand(c, word)
        found = {}
        for v, j, w, df in c.execute(
            "SELECT t.word,n,weight,df FROM token t JOIN vocab v ON v.word=t.word WHERE t.word IN ("
            + ngrams(variants)
            + ")",
            tuple(variants),
        ):
            idf = min(3.3, 1 + 0.48 * math.log((count + 2) / (df + 2)))
            val = w * idf * variants[v]
            if len(terms) > 5 and pos < 3 and w >= 8 and v == word:
                val *= 1.35
            found[j] = max(val, found.get(j, 0))
        for j, value in found.items():
            parts.setdefault(j, []).append(value)
    # A long commission may share the light, setting and action of a study
    # while asking for the material of a different one. Limit incidental hits.
    for j, weights in parts.items():
        matches = sorted(weights, reverse=True)
        totals[j] = sum(v * (1 if k < 3 else 0.52 ** (k - 2)) for k, v in enumerate(matches)) * (
            1 + 0.46 * min(3, len(matches))
        )
    if simple(query):
        for row in c.execute(
            "SELECT n FROM look WHERE instr(' '||normal,' '||?)>0", (simple(query),)
        ):
            totals[row["n"]] = totals.get(row["n"], 0) + 46
    # Preserve named styles and terms embedded in a brief, even if the subject is new.
    a = simple(query).split()[:70]
    phrases = list(
        set(
            " ".join(a[k : k + size])
            for k in range(len(a))
            for size in range(1, min(7, len(a) - k) + 1)
        )
    )
    if phrases:
        best = {}
        for key, j, weight in c.execute(
            "SELECT phrase,n,weight FROM phrase WHERE phrase IN (" + ngrams(phrases) + ")",
            tuple(phrases),
        ):
            size = key.count(" ") + 1
            val = weight * (1 + 0.76 * (size - 1))
            if 27 <= weight <= 29:
                val *= 1.65
            if len(terms) > 5 and " ".join(a[:size]) == key:
                val *= 1.4
            if weight >= 70 and (
                "style of " + key in " ".join(a) or "look of " + key in " ".join(a)
            ):
                val += 420
            best[j] = max(best.get(j, 0), val)
        for j, v in best.items():
            totals[j] = totals.get(j, 0) + v
    if n:
        totals[n] = 1000000
    elif terms:
        for candidate in near_names(c, simple(query)):
            totals[candidate] = totals.get(candidate, 0) + 900
    return totals


def facets(c):
    values = {
        k: [r[0] for r in c.execute("SELECT DISTINCT " + k + " FROM look ORDER BY " + k)]
        for k in FIELDS
    }
    values["school"] = [
        r[0]
        for r in c.execute(
            "SELECT DISTINCT classic FROM look WHERE classic IS NOT NULL ORDER BY classic"
        )
    ]
    return values


def find(c, args):
    query = " ".join(args.query).strip()
    restrained = args.simple or bool(re.search(r"\bsimple\b", query, re.I))
    if restrained:
        query = re.sub(r"\bsimple\b", "", query, flags=re.I).strip()
    match = identify(c, query, False) if query else None
    if query and re.fullmatch(r"(?:style\s*)?#?\s*\d{1,3}[a-d]?", query, re.I):
        scores = {match: 1} if match else {}
    else:
        scores = rank(c, query, match) if query else None
    where = []
    params = []
    for k in FIELDS:
        val = getattr(args, k, None)
        if val:
            where.append(k + "=? COLLATE NOCASE")
            params.append(val)
    if args.classics:
        where.append("classic IS NOT NULL")
    if restrained:
        where.append("n IN (SELECT n FROM focus WHERE restrained=1)")
    if args.new:
        where.append("n IN (SELECT n FROM focus WHERE recent=1)")
    if getattr(args, "new_subject", False):
        where.append("n IN (SELECT n FROM adapt)")
    if args.school:
        label = args.school.lower()
        where.append("classic=? COLLATE NOCASE")
        params.append(
            {
                "film": "Cinematography",
                "cinema": "Cinematography",
                "photography": "Cinematography",
                "art": "Painting",
                "world": "World traditions",
                "traditions": "World traditions",
            }.get(label, label)
        )
    if not query and not where:
        raise SystemExit(
            "Give find a short description, a number or a filter. Use facets for the available filters."
        )
    if scores is not None:
        if not scores:
            return []
        where.append("n IN (" + ngrams(scores) + ")")
        params.extend(scores)
    sql = "SELECT n,id,name,title,family,mood,signature FROM look WHERE " + " AND ".join(where)
    results = c.execute(sql, params).fetchall()
    results.sort(key=lambda r: (-(scores or {}).get(r["n"], 0), r["n"]))
    if match and results and results[0]["n"] == match:
        return [dict(results[0])]
    if scores and results:
        threshold = 0.38 * scores[results[0]["n"]]
        results = [r for r in results if scores[r["n"]] >= threshold]
    return [dict(r) for r in results[: args.limit]]


def record(c, key):
    n = identify(c, key)
    if SPLIT:
        return json.loads((LIBRARY / "recipes" / f"{n}.json").read_bytes())
    return json.loads(c.execute("SELECT body FROM recipe WHERE n=?", (n,)).fetchone()[0])


def neighbors(c, key, limit):
    x = record(c, key)
    f = x["recipe"]
    scores = rank(c, x["style"] + " " + " ".join(f["tags"]), None)
    rows = c.execute(
        "SELECT n,id,name,title,family,mood,signature,collection,light,scale,camera,movement,colour FROM look WHERE n<>?",
        (x["number"],),
    )

    def points(y):
        near = x["visual"].get("near", [])
        proximity = 10 - 0.5 * near.index(y["id"]) if y["id"] in near else 0
        return (
            proximity
            + 0.16 * scores.get(y["n"], 0)
            + sum(
                w
                for k, w in {
                    "family": 12,
                    "collection": 4,
                    "mood": 3,
                    "light": 4,
                    "camera": 2,
                    "movement": 2,
                    "scale": 3,
                    "colour": 2,
                }.items()
                if y[k]
                == (
                    x["visual"]["colour"]
                    if k == "colour"
                    else x.get("collection")
                    if k == "collection"
                    else f[k]
                )
            )
        )

    return [
        {k: r[k] for k in ("n", "id", "name", "title", "family", "mood", "signature")}
        for r in sorted(rows, key=lambda r: (-points(r), r["n"]))[:limit]
    ]


def local(x, verify=False):
    hint = BASE / "references" / "style-atlas.local"
    locations = [os.environ.get("CPP_STYLE_ATLAS")]
    if hint.is_file():
        locations.append(hint.read_text().strip())
    locations.append(str(Path.cwd()))
    for name in locations:
        if not name:
            continue
        root = Path(name).expanduser()
        p = root / "clips" / (x["id"] + ".mp4")
        if not (p.is_file() and (root / "library.json").is_file()):
            continue
        if verify and hashlib.sha256(p.read_bytes()).hexdigest() != x["sha256"]:
            continue
        return root


def summary(x):
    r = x["recipe"]
    return "\n".join(
        [
            f"#{x['number']:02d}  {x['style']} — "
            + (x.get("classic", {}).get("direction") or r["signature"]),
            "Form — " + r["form"],
            "Surface — " + r["surface"],
            "Light — " + r["optics"],
            "Motion — " + r["timing"],
            f"Check frame {r['frame']} — " + r["check"],
        ]
    )


def show(c, x):
    r = x["recipe"]
    note = [
        f"#{x['number']:02d}  {x['style']}"
        + ("  ·  " + x["title"] if x["title"] != x["style"] else ""),
        " · ".join(
            dict.fromkeys(
                [
                    x.get("collection", ""),
                    r["family"],
                    r["mood"],
                    r["scale"],
                    r["camera"],
                    r["light"],
                    r["movement"],
                ]
            )
        ),
        x.get("classic", {}).get("direction") or r["signature"],
        "Example — " + x["action"],
        "",
    ]
    for k, t in [
        ("form", "Form"),
        ("surface", "Surface"),
        ("optics", "Light and lens"),
        ("timing", "Motion"),
    ]:
        note.append(t + " — " + r[k])
    note.extend(
        [
            "",
            f"Check frame {r['frame']} at {r['frame'] / 24:.2f} s — " + r["check"],
            ("Control — " + r["bypass"].rstrip(".") + ". " + x["control"])
            if x.get("control")
            else "Test a change — " + r["bypass"],
            ("Change the subject — " if x.get("extension") else "Suggested prompt — ")
            + x["transfer"],
            "C++ — src/" + x["id"][:-1] + "/  " + r["source"],
        ]
    )
    if x.get("classic"):
        note.insert(1, "Classics · " + x["classic"]["category"])
    root = local(x, True)
    if root:
        if (root / "Watch.html").is_file():
            note.append("Viewer — " + (root.resolve() / "Watch.html").as_uri() + "#" + x["id"])
        note.append("Film — " + str(root.resolve() / "clips" / (x["id"] + ".mp4")))
        link = x.get("variant")
        if link:
            p = root.resolve() / "controls" / (x["id"] + ".mp4")
            if p.is_file() and hashlib.sha256(p.read_bytes()).hexdigest() == link["sha256"]:
                note.append("Control film — " + str(p))
    elif (
        asset(x).is_file()
        if SPLIT
        else c.execute("SELECT length(clip) FROM sample WHERE n=?", (x["number"],)).fetchone()[0]
    ):
        note.append(
            f"Motion sample — python3 scripts/styles.py sample {x['number']} ./example-{x['number']}.mp4"
        )
    note.append(f"Build — python3 scripts/styles.py extract {x['number']} ./study-{x['number']}")
    if x.get("other"):
        note.append(
            f"Available with --new-subject — {x['other']['title']}. {x['other']['note']} Use with sample or extract."
        )
    return "\n".join(note)


def entry(x):
    e = x.get("entry")
    if not e:
        raise SystemExit("No entry map is available for this take.")
    prefix = f"src/{x['id'][:-1]}/"
    return dict(
        number=x["number"],
        style=x["style"],
        take=x["id"][-1],
        main=prefix + e["main"],
        start=prefix + e["start"],
        shared=e["shared"],
        keep=e["keep"],
        change=e["change"],
        symbols=x["recipe"]["source"],
    )


def unpack_archive(data, dest):
    with zipfile.ZipFile(io.BytesIO(data)) as z:
        for entry in z.infolist():
            f = PurePosixPath(entry.filename)
            if f.is_absolute() or ".." in f.parts or "\\" in str(f) or entry.file_size > 4 * 2**20:
                raise SystemExit("Invalid source entry.")
            path = dest.joinpath(*f.parts)
            if entry.is_dir():
                path.mkdir(parents=True, exist_ok=True)
                continue
            path.parent.mkdir(parents=True, exist_ok=True)
            with path.open("xb") as out:
                out.write(z.read(entry))


def adaptation(x):
    if not x.get("other"):
        raise SystemExit(
            "This style has one subject. Use find --new-subject to see options with a second example."
        )
    return x["other"]


def asset(x, new_subject=False):
    n = str(x["number"])
    path = BASE / "assets" / "clips" / (n + ("-second.mp4" if new_subject else ".js"))
    if path.is_file() or new_subject:
        return path
    return LIBRARY / "previews" / (n + ".mp4")


def portable_clip(x, new_subject):
    movie = asset(x, new_subject)
    if not movie.is_file():
        raise SystemExit(
            "Use the complete download in GitHub Releases for this movie, or use extract and bash run.sh to render it offline."
        )
    data = movie.read_bytes()
    if movie.suffix == ".js":
        # The downloadable viewer and standalone skill share a single, file-safe
        # copy per clip. Decode the string as data. Never execute the JavaScript.
        tag = x["id"] + "-" + x["sha256"][:14]
        prefix = f'window.atlasCloseUp("{tag}","'.encode()
        data = data.rstrip()
        if not data.startswith(prefix) or not data.endswith(b'");'):
            raise SystemExit("Incorrect movie identifier or invalid media envelope.")
        data = base64.b64decode(data[len(prefix) : -3], validate=True)
    if data[4:8] != b"ftyp":
        raise SystemExit("Invalid movie data.")
    return data


def sample(c, x, path, new_subject=False):
    f = path.expanduser().absolute()
    if f.suffix.lower() != ".mp4":
        raise SystemExit("Use a new .mp4 path.")
    if new_subject:
        adaptation(x)
    root = local(x)
    clip = None
    if root:
        source = root / ("examples" if new_subject else "clips") / (x["id"] + ".mp4")
        if source.is_file():
            data = source.read_bytes()
            if hashlib.sha256(data).hexdigest() == (x["other"] if new_subject else x)["sha256"]:
                clip = data
    if not clip:
        if SPLIT:
            clip = portable_clip(x, new_subject)
        else:
            table = "adapt" if new_subject else "sample"
            clip = c.execute("SELECT clip FROM " + table + " WHERE n=?", (x["number"],)).fetchone()[
                0
            ]
    if not clip:
        raise SystemExit("No quick sample is attached. Use extract to build the original locally.")
    f.parent.mkdir(parents=True, exist_ok=True)
    with f.open("xb") as out:
        out.write(clip)
    return str(f)


def copy_source(source, out):
    # Ignore generated proofs and executables if someone has built in the source tree.
    allowed = {
        ".cc",
        ".cpp",
        ".cxx",
        ".inc",
        ".h",
        ".hh",
        ".hpp",
        ".ipp",
        ".inl",
        ".tpp",
        ".sh",
        ".py",
        ".json",
        ".webp",
        ".md",
    }
    if source.is_symlink() or not source.is_dir():
        raise SystemExit(f"Missing or invalid study directory {source.name}")
    for file in source.rglob("*"):
        rel = file.relative_to(source)
        if file.is_symlink():
            raise SystemExit("Unexpected symlink in study source.")
        if file.suffix not in allowed or not file.is_file():
            continue
        if any(
            part.startswith(".") or part in ("scratch", "clips", "__pycache__")
            for part in rel.parts
        ):
            continue
        target = out / rel
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(file, target)
        if file.suffix == ".sh":
            target.chmod(0o755)


def extract(c, x, path, new_subject=False):
    dst = path.expanduser().absolute()
    if dst.exists() or dst.is_symlink():
        raise SystemExit("Choose a new output directory. Existing files were left in place.")
    if new_subject or x.get("extension"):
        if SPLIT:
            if new_subject:
                adaptation(x)
            source = (
                LIBRARY / "second" / str(x["number"])
                if new_subject
                else LIBRARY / "source" / x["id"]
            )
            dst.parent.mkdir(parents=True, exist_ok=True)
            with tempfile.TemporaryDirectory(dir=dst.parent, prefix="style-") as tmp:
                out = Path(tmp) / "project"
                copy_source(source, out)
                if not (out / "run.sh").is_file():
                    raise SystemExit("Incomplete study source.")
                out.rename(dst)
            return str(dst)
        if new_subject:
            other = adaptation(x)
            src = c.execute("SELECT archive FROM adapt WHERE n=?", (x["number"],)).fetchone()[0]
            expected = other["sourceSha256"]
        else:
            src, expected = c.execute(
                "SELECT archive,digest FROM unit WHERE code=?", (x["id"],)
            ).fetchone()
        if hashlib.sha256(src).hexdigest() != expected:
            raise SystemExit("Source archive checksum failed.")
        dst.parent.mkdir(parents=True, exist_ok=True)
        with tempfile.TemporaryDirectory(dir=dst.parent, prefix="style-") as tmp:
            unpack_archive(src, Path(tmp))
            folders = list(Path(tmp).iterdir())
            if len(folders) != 1 or not (folders[0] / "run.sh").is_file():
                raise SystemExit("Expected one build directory.")
            for script in folders[0].rglob("*.sh"):
                script.chmod(0o755)
            folders[0].rename(dst)
        return str(dst)
    dst.parent.mkdir(parents=True, exist_ok=True)
    code = x["id"]
    u = code[:-1]
    letter = code[-1]
    if not SPLIT:
        src, expected = c.execute("SELECT archive,digest FROM unit WHERE code=?", (u,)).fetchone()
        if hashlib.sha256(src).hexdigest() != expected:
            raise SystemExit("Source archive checksum failed.")
    with tempfile.TemporaryDirectory(dir=dst.parent, prefix="style-") as tmp:
        out = Path(tmp) / "study"
        out.mkdir()
        unit = out / "src" / u
        if SPLIT:
            copy_source(LIBRARY / "source" / u, unit)
        else:
            unpack_archive(src, unit)
        (unit / "scratch").mkdir(exist_ok=True)
        helper = out / "tools"
        helper.mkdir()
        printer = (
            (LIBRARY / "print_study.py").read_text(encoding="utf-8")
            if SPLIT
            else c.execute("SELECT body FROM tool WHERE id=?", ("render",)).fetchone()[0]
        )
        (helper / "render.py").write_text(printer, encoding="utf-8")
        (unit / (letter + ".json")).write_text(
            json.dumps(
                {
                    k: x[k]
                    for k in (
                        "style",
                        "title",
                        "action",
                        "mechanism",
                        "risk",
                        "poster",
                        "control",
                        "transfer",
                    )
                },
                indent=2,
                ensure_ascii=False,
            )
            + "\n",
            encoding="utf-8",
        )
        rec = out / "recipe.json"
        rec.write_text(json.dumps(x, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")
        tile = (
            (LIBRARY / "stills" / f"{x['number']}.webp").read_bytes()
            if SPLIT
            else c.execute("SELECT image FROM sample WHERE n=?", (x["number"],)).fetchone()[0]
        )
        (out / "reference.webp").write_bytes(tile)
        script = (
            '#!/bin/bash\nset -eu\ncd "$(dirname "$0")"\nexec python3 tools/render.py '
            + code
            + ' "$@"\n'
        )
        (out / "run.sh").write_text(script)
        notes = f"""# {x["style"]}

{x["recipe"]["signature"]}

The code in src/{u}/ builds the full scene. Start at {x["recipe"]["source"]}.
Take {letter} is the selected demonstration. The adjacent studies share some of this renderer. Follow the selected take’s entry point.
Use recipe.json for the measurements, tests and the new-subject prompt. The still is for visual reference only.

## Reproduce

Use Python 3, a C++20 compiler (clang++), FFmpeg with libx264 and ffprobe on the path.
Run the following from this directory. The diagnostic frame is zero based.

    bash run.sh --preview {x["recipe"]["frame"]}
    bash run.sh
    bash run.sh --control

The native proof appears in src/{u}/scratch/. The original print goes to clips/{code}.mp4.
The paired control is src/{u}/scratch/{letter}-control.mp4. Each silent film runs for 144 frames at 24 fps.
The same source works without the gallery or any network services.
Read the instructions and build.sh before compiling. Use a new directory for edits.
Treat the supplied still as a reference. Rebuild the properties in the scene you were asked to make.
Verify that their effect survives motion, a different camera angle and a change of subject.
"""
        if "entry" in x:
            m = x["entry"]
            notes += f"""
## Inside src/{u}/

Start at {m["main"]} and follow take {letter} to {m["start"]}.

{m["shared"]}

{m["keep"]}

{m["change"]}
"""
        notes += """
## Make your own print

After editing the C++ scene, select a range within the 144 frames. This example writes four seconds at 24 fps with a fresh title and preserves the previous print.

    bash run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new action with its own timeline, put your C++20 program in shot.cpp. You can include the original headers by name. The printer compiles this file alone. It passes width, height, first frame and frame count as four command line arguments, without a take letter. Write exactly one packed RGB24 image to stdout per frame. Use stderr for diagnostics.

    bash run.sh --solo shot.cpp --preview 20
    bash run.sh --solo shot.cpp --frames 168 --output solo.mp4

Paths are relative to this project unless absolute. Use --width 512 to proof at half size. Shortening the frame range selects part of the existing motion. Change the C++ timing if the entire action needs to fit a new duration. Use --help for options.
"""
        (out / "README.md").write_text(notes, encoding="utf-8")
        dst.mkdir()
        try:
            for f in out.iterdir():
                f.replace(dst / f.name)
        except BaseException:
            shutil.rmtree(dst)
            raise
    return f"{dst}\nFrom there run bash run.sh --preview {x['recipe']['frame']} or bash run.sh for the film. Add --control to render the comparison."


def main():
    a = argparse.ArgumentParser(description=__doc__)
    sub = a.add_subparsers(dest="op", required=True)
    for op, label in [
        ("find", "Rank a few descriptions or filter by a facet."),
        ("show", "Read one recipe and locate its example."),
        ("related", "Find nearby visual approaches."),
        ("sample", "Copy one silent motion reference to a new MP4."),
        ("extract", "Write one local C++ build to a new directory."),
        ("facets", "Show the available filters."),
    ]:
        p = sub.add_parser(op, help=label)
        if op == "find":
            p.add_argument("query", nargs="*")
            p.add_argument(
                "--classics", action="store_true", help="Only named traditions and techniques."
            )
            p.add_argument(
                "--simple", action="store_true", help="One clear visual idea, restrained staging."
            )
            p.add_argument(
                "--new",
                action="store_true",
                help="Explore the latest collection of independent studies.",
            )
            p.add_argument("--school", help="One classic discipline. Use facets for the names.")
            for f in FIELDS:
                p.add_argument(
                    "--" + f, *({"colour": ["--color"], "family": ["--medium"]}.get(f, []))
                )
        elif op != "facets":
            p.add_argument("style", help="Library number, exact style name or code")
        if op == "show":
            p.add_argument(
                "--full",
                action="store_true",
                help="Add the example, transfer, comparison and build notes.",
            )
        if op in ("sample", "extract"):
            p.add_argument("output", type=Path)
        else:
            p.add_argument("--json", action="store_true")
        if op in ("find", "sample", "extract"):
            p.add_argument(
                "--new-subject",
                action="store_true",
                help="Select the second example, where available.",
            )
        if op in ("find", "related"):
            p.add_argument("--limit", type=int, choices=range(1, 9), default=3)
    code = sub.add_parser(
        "code", help="Find the entry point and the parts to keep or change for a new subject."
    )
    code.add_argument("style", help="A style number or exact name")
    code.add_argument("--json", action="store_true")
    args = a.parse_args()
    with contextlib.closing(connect()) as c:
        if args.op == "facets":
            result = facets(c)
        elif args.op == "find":
            result = find(c, args)
            text = " " + simple(" ".join(args.query)) + " "
            for hit in result:
                if SPLIT:
                    row = c.execute(
                        "SELECT title,note,terms FROM adapt WHERE n=?", (hit["n"],)
                    ).fetchone()
                    if not row:
                        continue
                    alt = dict(title=row["title"], note=row["note"], terms=json.loads(row["terms"]))
                else:
                    if not c.execute("SELECT 1 FROM adapt WHERE n=?", (hit["n"],)).fetchone():
                        continue
                    alt = record(c, str(hit["n"]))["other"]
                if args.new_subject or any(
                    " " + simple(s) + " " in text for s in alt.get("terms", []) + [alt["title"]]
                ):
                    hit.update(second=alt["title"], cue=alt["note"])
        elif args.op == "related":
            result = neighbors(c, args.style, args.limit)
        else:
            x = record(c, args.style)
            if args.op == "extract":
                print(extract(c, x, args.output, args.new_subject))
                return
            if args.op == "sample":
                print(sample(c, x, args.output, args.new_subject))
                return
            result = entry(x) if args.op == "code" else x
        if args.json:
            print(json.dumps(result, ensure_ascii=False, indent=2))
            return
        if args.op == "code":
            print(f"#{result['number']:02d}  {result['style']}  ·  Take {result['take']}")
            print(result["main"] + " → " + result["start"])
            print(result["shared"], result["keep"], result["change"], result["symbols"], sep="\n")
        elif args.op == "facets":
            for k, v in result.items():
                print("--" + k + "  " + ", ".join(v))
            print(
                "--simple  Restrained staging\n--new-subject  A second example with a different subject"
            )
        elif args.op in ("find", "related"):
            if not result:
                print("No match. Try fewer words, a different material, or facets.")
                return
            for x in result:
                cue = (
                    x["second"] + " (--new-subject). " + x["cue"]
                    if "second" in x
                    else x["signature"]
                )
                print(f"#{x['n']:02d}  {x['name']} · {x['family']} · {x['mood']} — {cue}")
        else:
            print(show(c, result) if args.full else summary(result))


if __name__ == "__main__":
    try:
        main()
    except (OSError, sqlite3.Error, zipfile.BadZipFile) as e:
        sys.exit(str(e))
