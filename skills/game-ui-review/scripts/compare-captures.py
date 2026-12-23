"""Pair two local screenshot manifests and write a linked HTML review sheet."""
import argparse
import hashlib
import json
import struct
import sys
from html import escape
from pathlib import Path


def index(manifest, tags, fallback_case=None):
    doc = json.loads(manifest.read_text(encoding="utf-8-sig"))
    case, motion = doc.get("case", fallback_case), doc.get("reduced_motion_requested")
    if not isinstance(case, str) or not case.strip() or type(motion) is not bool:
        raise ValueError(f"{manifest}: need a case name and boolean reduced_motion_requested")
    result = {}
    for row in doc["captures"]:
        tag = row["tag"]
        if tags and tag not in tags:
            continue
        if row.get("accepted") is False:
            raise ValueError(f"Capture was rejected by the runner: {tag}")
        path = (manifest.parent / row["name"]).resolve()
        if not path.is_relative_to(manifest.parent.resolve()):
            raise ValueError(f"Capture escapes manifest directory: {tag}")
        data = path.read_bytes()
        if data[:16] != b"\x89PNG\r\n\x1a\n\x00\x00\x00\rIHDR":
            raise ValueError(f"Expected PNG: {path}")
        width, height = struct.unpack(">II", data[16:24])
        if (row["width"], row["height"]) != (width, height):
            raise ValueError(f"Viewport mismatch: {path}")
        sha = hashlib.sha256(data).hexdigest()
        if (row.get("sha256", sha) != sha or row.get("bytes", len(data)) != len(data)
                or ("sha1" in row and hashlib.sha1(data).hexdigest() != row["sha1"])):
            raise ValueError(f"Capture no longer matches manifest: {path}")
        key = (case, tag, width, height, motion)
        if key in result:
            raise ValueError(f"Ambiguous capture: {key}")
        result[key] = (path, sha)
    return result


def figure(label, item, size, crop):
    if item is None:
        return f"<figure><figcaption>{label}: missing</figcaption></figure>"
    uri = escape(item[0].as_uri(), quote=True)
    width, height = size
    x, y, w, h = crop or (0, 0, width, height)
    if min(x, y) < 0 or min(w, h) <= 0 or x+w > width or y+h > height:
        raise ValueError(f"Crop exceeds {width}x{height}: {crop}")
    return (f'<figure><figcaption><a href="{uri}">{label} · original</a></figcaption>'
            f'<svg viewBox="{x} {y} {w} {h}"><image href="{uri}" width="{width}" height="{height}"/></svg></figure>')


def run(args):
    before, after = (index(p, args.tag, args.case) for p in (args.before, args.after))
    keys = sorted(before.keys() | after.keys())
    if not keys or set(args.tag or []) - {k[1] for k in keys}:
        raise ValueError("Missing requested capture tag or empty comparison")
    if args.output.suffix.lower() != ".html":
        raise ValueError("Choose an .html output file")
    parts = ['<!doctype html><meta charset="utf-8"><title>Capture comparison</title>',
             '<style>body{font:16px system-ui;margin:24px}section{display:flex;gap:12px}figure{flex:1;min-width:0;margin:0}svg{width:100%;display:block}figcaption{margin-bottom:6px}</style>',
             '<h1>Capture comparison</h1>',
             f'<p>Before: {escape(str(args.before.resolve()))}<br>After: {escape(str(args.after.resolve()))}</p>']
    matched = 0
    changed = 0
    for key in keys:
        case, tag, w, h, motion = key
        left, right = before.get(key), after.get(key)
        status = "unpaired"
        if left and right:
            matched += 1
            changed += left[1] != right[1]
            status = "identical PNG" if left[1] == right[1] else "different PNG"
        parts.append(f'<h2>{escape(case)} / {escape(tag)}</h2><p>{w} × {h}, '
                     f'{"reduced" if motion else "normal"} motion · {status}</p><section>')
        parts.extend((figure("Before", left, (w,h), args.crop), figure("After", right, (w,h), args.crop), "</section>"))
    args.output.write_text("\n".join(parts), encoding="utf-8")
    print(f"Paired {matched}; different PNGs {changed}; unpaired {len(keys)-matched} | {args.output.resolve()}")
    return matched != len(keys)


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("before", type=Path)
    p.add_argument("after", type=Path)
    p.add_argument("--tag", action="append", help="Include this capture tag (repeatable)")
    p.add_argument("--case", help="Scenario identity for manifests that omit case; verify both run configurations first")
    p.add_argument("--crop", nargs=4, type=int, metavar=("X","Y","WIDTH","HEIGHT"))
    p.add_argument("--output", required=True, type=Path)
    try:
        sys.exit(int(run(p.parse_args())))
    except (ValueError, TypeError, KeyError, OSError, struct.error) as e:
        sys.exit(str(e))
