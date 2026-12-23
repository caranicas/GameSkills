"""Check named invariants on two observed UI snapshots. Paths are JSON Pointers."""
import argparse
import json
import math
import re
import sys
from pathlib import Path


def lookup(obj, pointer):
    if pointer and not pointer.startswith("/"):
        raise ValueError(f"Expected a JSON Pointer: {pointer}")
    for segment in pointer.split("/")[1:]:
        if re.search(r"~(?![01])", segment):
            raise ValueError(f"Invalid pointer escape: {pointer}")
        key = segment.replace("~1", "/").replace("~0", "~")
        if isinstance(obj, list) and re.fullmatch(r"0|[1-9][0-9]*", key):
            obj = obj[int(key)]
        elif isinstance(obj, dict) and key in obj:
            obj = obj[key]
        else:
            raise ValueError(f"Missing observation: {pointer}")
    return obj


def run(args):
    if not (args.same or args.near or args.changed):
        raise ValueError("Specify at least one invariant")
    def load(path, pointer):
        return lookup(json.loads(path.read_text(encoding="utf-8-sig")), pointer)
    before, after = load(args.before, args.before_at), load(args.after, args.after_at)
    failures = []
    for op, pointers in (("same", args.same), ("changed", args.changed)):
        for pointer in pointers:
            a, b = lookup(before, pointer), lookup(after, pointer)
            equal = json.dumps(a, sort_keys=True, allow_nan=False) == json.dumps(b, sort_keys=True, allow_nan=False)
            if equal != (op == "same"):
                failures.append(f"{op} {pointer}")
    for pointer, limit in args.near:
        a, b, tolerance = lookup(before, pointer), lookup(after, pointer), float(limit)
        if not all(type(n) in (int, float) and math.isfinite(n) for n in (a, b, tolerance)) or tolerance < 0:
            raise ValueError(f"Expected finite numbers and nonnegative tolerance: {pointer}")
        if abs(a-b) > tolerance:
            failures.append(f"{pointer}: {a} -> {b}, tolerance {tolerance}")
    if failures:
        raise ValueError("FAIL | " + " | ".join(failures))
    print(f"PASS | {len(args.same) + len(args.changed) + len(args.near)} transition checks | {args.before_at} -> {args.after_at}")


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("before", type=Path)
    p.add_argument("after", type=Path)
    p.add_argument("--before-at", default="")
    p.add_argument("--after-at", default="")
    p.add_argument("--same", action="append", default=[])
    p.add_argument("--changed", action="append", default=[])
    p.add_argument("--near", nargs=2, metavar=("POINTER", "TOLERANCE"), action="append", default=[])
    try:
        run(p.parse_args())
    except (ValueError, KeyError, IndexError, OSError, TypeError) as e:
        sys.exit(str(e))
