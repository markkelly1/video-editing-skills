#!/usr/bin/env python3
"""Find moments to inspect in three aligned scalar traces. Python 3, standard library."""
import argparse
import csv
import json
import math
from collections import defaultdict
from statistics import median


def number(value):
    if not value.strip():
        return None
    x = float(value)
    if not math.isfinite(x):
        raise ValueError("nonfinite observation (use a blank for missing evidence)")
    return x


def read_tracks(stream):
    table = csv.DictReader(stream)
    names = ["shot", "frame", "feature", "target", "before", "after"]
    if table.fieldnames != names:
        raise ValueError("expected header " + ",".join(names))
    groups = defaultdict(dict)
    for row in table:
        try:
            if None in row or None in row.values():
                raise ValueError("wrong column count")
            group = row["shot"].strip(), row["feature"].strip()
            f = int(row["frame"])
            if not all(group) or f < 0:
                raise ValueError("use a shot, feature and nonnegative frame")
            if f in groups[group]:
                raise ValueError("duplicate shot, feature and frame")
            groups[group][f] = tuple(number(row[name]) for name in names[3:])
        except ValueError as exc:
            raise ValueError(f"line {table.line_num}: {exc}") from exc
    if not groups:
        raise ValueError("no tracks")
    return groups


def peak(values, track, step=False):
    if not values:
        return None
    f = max(values, key=values.get)
    names = ("target", "before", "after")
    item = {"frame": f, "amount": values[f], **dict(zip(names, track[f]))}
    if step:
        item["previous_frame"] = {"frame": f-1, **dict(zip(names, track[f-1]))}
    return item


def summarize(group, track):
    # Compare the same observations for both versions. Preserve holes in the timeline.
    rows = sorted(track)
    valid = [f for f in rows if None not in track[f]]
    result = {"shot": group[0], "feature": group[1], "paired": len(valid),
              "rows": len(rows), "unpaired": [f for f in rows if None in track[f]],
              "unlisted_between": [[a + 1, b - 1] for a, b in zip(rows, rows[1:]) if b > a + 1]}
    if not valid:
        return result
    errors = {}
    for idx, name in ((1, "before"), (2, "after")):
        diff = {f: track[f][idx] - track[f][0] for f in valid}
        err = errors[name] = {f: abs(d) for f, d in diff.items()}
        magnitudes = sorted(err.values())
        # Change in signed error is the difference in per-frame displacement.
        step = {f: abs(d - diff[f-1]) for f, d in diff.items() if f-1 in diff}
        result[name] = {"median_abs": median(magnitudes),
                        "p90_abs": magnitudes[math.ceil(0.90 * len(valid)) - 1],
                        "median_signed": median(diff.values()),
                        "worst": peak(err, track), "worst_step_ending": peak(step, track, True)}
    change = {f: errors["after"][f] - errors["before"][f] for f in valid}
    result["largest_regression"] = peak({f: d for f, d in change.items() if d > 0}, track)
    return result


def show(report):
    print(f"{report['shot']} / {report['feature']}   {report['paired']}/{report['rows']} paired")
    if report['unpaired'] or report['unlisted_between']:
        print("  unknown", report['unpaired'], "  unlisted ranges", report['unlisted_between'])
    if not report['paired']:
        return
    a, b = report['before'], report['after']
    print(f"  median |error| {a['median_abs']:.3g} → {b['median_abs']:.3g}   "
          f"p90 {a['p90_abs']:.3g} → {b['p90_abs']:.3g}")
    for name, mark in [('worst error', b['worst']), ('change in error', b['worst_step_ending']),
                       ('regression', report['largest_regression'])]:
        if mark and mark['amount'] > 0:
            print(f"  {name} {mark['amount']:.3g} at frame {mark['frame']}   "
                  f"target {mark['target']:.4g}   before {mark['before']:.4g}   after {mark['after']:.4g}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("csv", help="shot,frame,feature,target,before,after (blank value = unknown)")
    parser.add_argument("--json", action="store_true", help="include raw values and preceding step samples")
    args = parser.parse_args()
    try:
        with open(args.csv, encoding="utf-8-sig", newline="") as stream:
            groups = read_tracks(stream)
        reports = [summarize(g, groups[g]) for g in sorted(groups)]
        if args.json:
            print(json.dumps(reports, allow_nan=False, indent=2))
        else:
            for report in reports:
                show(report)
    except (OSError, ValueError, csv.Error) as exc:
        parser.error(str(exc))


if __name__ == "__main__":
    main()
