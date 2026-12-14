"""Copy the skills into an assistant's skills folder (default: ~/.claude/skills)."""
import argparse
import shutil
from pathlib import Path

p = argparse.ArgumentParser(description=__doc__)
p.add_argument("--to", type=Path, default=Path.home() / ".claude" / "skills")
p.add_argument("--replace", action="store_true", help="replace skills that are already installed")
p.add_argument("names", nargs="*", help="skills to install; all when omitted")
a = p.parse_args()
source = Path(__file__).resolve().parent / "skills"
available = sorted(d.name for d in source.iterdir() if (d / "SKILL.md").is_file())
unknown = set(a.names) - set(available)
if unknown:
    p.error(f"unknown skill: {', '.join(sorted(unknown))}. Available: {', '.join(available)}")
for name in a.names or available:
    target = a.to / name
    if target.exists():
        if not a.replace:
            print(f"kept      {target} (already there; use --replace to update)")
            continue
        shutil.rmtree(target)
    shutil.copytree(source / name, target, ignore=shutil.ignore_patterns("__pycache__"))
    print(f"installed {target}")
