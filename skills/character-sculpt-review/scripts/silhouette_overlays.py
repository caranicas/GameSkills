"""Score seven aligned silhouettes with Pillow.

Usage: python silhouette_overlays.py views.json output_directory
The JSON file contains a list of seven objects in turnaround order, e.g.
{"view":"Front", "reference":"front.png", "current":"new.png", "previous":"old.png"}.
Use distinct view labels. Supply previous for every view or omit it throughout.
If a reference direction is missing, set "reference": null and supply a nonempty
"reason". Its model silhouettes remain visible but are excluded from both means.
Paths are relative to the JSON file. Use a distinct reference file per matched view.
Supply pre-aligned, equal-size white-on-black 1-bit or 8-bit grayscale masks or
transparent PNGs. Alpha or luminance >=128 counts as foreground.
Writes scores.json, overlay.png and a replayable views.json with lossless masks
in a new directory. No registration or camera fitting is done here.
"""

import argparse
import hashlib
import json
from pathlib import Path
from statistics import mean

from PIL import Image, ImageChops, ImageDraw, ImageFont


def mask(path):
    with Image.open(path) as im:
        if "A" in im.getbands() or "transparency" in im.info:
            channel = im.convert("RGBA").getchannel("A")
        elif im.mode in ("L", "1"):
            channel = im.convert("L")
        else:
            raise ValueError(f"{path} needs a 1-bit or 8-bit grayscale mask or an alpha channel")
        result = channel.point(lambda v: 255 if v >= 128 else 0)
    bounds = result.getbbox()
    if not bounds or 0 in bounds[:2] or bounds[2] == result.width or bounds[3] == result.height:
        raise ValueError(f"Empty mask or silhouette touching the frame in {path}")
    return result


def compare(ref, model):
    if model.size != ref.size:
        raise ValueError("Register both masks on the same canvas first")
    common = ImageChops.darker(ref, model)
    union = ImageChops.lighter(ref, model)
    score = 100 * common.histogram()[255] / union.histogram()[255]
    overlay = Image.new("RGB", ref.size, "#f3f1ec")
    for region, color in ((ref, "#068b99"), (model, "#e05f28"), (common, "#242931")):
        overlay.paste(color, mask=region)
    return score, overlay


def review(manifest, output):
    rows = json.loads(manifest.read_text(encoding="utf-8-sig"))
    if not isinstance(rows, list) or len(rows) != 7 or not all(
        isinstance(row, dict) and isinstance(row.get("view"), str) for row in rows
    ):
        raise ValueError("Expected a list of seven labeled views")
    labels = [row["view"].strip().casefold() for row in rows]
    if not all(labels) or len(set(labels)) != 7:
        raise ValueError("Expected seven distinct labeled views")
    references = set()
    for row in rows:
        if "reference" not in row:
            raise ValueError(f"Missing reference field for {row['view']}")
        if row["reference"] is None:
            reason = row.get("reason")
            if not isinstance(reason, str) or not reason.strip():
                raise ValueError(f"Explain the unmatched direction for {row['view']} in reason")
        else:
            if not isinstance(row["reference"], str) or not row["reference"].strip():
                raise ValueError(f"Missing reference mask for {row['view']}")
            reference_path = manifest.parent / row["reference"]
            source = reference_path.stat()
            identity = (source.st_dev, source.st_ino) if source.st_ino else reference_path.resolve()
            if identity in references:
                raise ValueError(f"Reference drawing reused for {row['view']}")
            references.add(identity)
    if all(row["reference"] is None for row in rows):
        raise ValueError("At least one matching reference is needed to score the turnaround")
    versions = ["current"]
    if any("previous" in r for r in rows):
        if not all("previous" in r for r in rows):
            raise ValueError("Incomplete previous turnaround")
        versions.insert(0, "previous")
    masks = {}
    replay = []
    for index, row in enumerate(rows):
        saved = row.copy()
        sizes = set()
        for role in ["reference", *versions]:
            if role == "reference" and row[role] is None:
                continue
            if not isinstance(row.get(role), str) or not row[role].strip():
                raise ValueError(f"Missing {role} mask for {row['view']}")
            key = f"{index:02}-{role}.png"
            masks[key] = mask(manifest.parent / row[role])
            sizes.add(masks[key].size)
            saved[role] = key
        if len(sizes) != 1:
            raise ValueError(f"Canvas sizes differ for {row['view']}")
        replay.append(saved)

    board = Image.new("RGB", (7 * 270, 74 + 490 * len(versions)), "#f3f1ec")
    draw = ImageDraw.Draw(board)
    font = ImageFont.load_default(size=20)
    for i, (text, color) in enumerate((("Shared", "#242931"), ("Drawing only", "#068b99"),
                                       ("Model only", "#cb4c15"))):
        draw.text((50 + i * 245, 20), text, font=font, fill=color)
    scores = []
    for i, row in enumerate(replay):
        ref = masks.get(row["reference"])
        entry = {"view": row["view"]}
        if ref is None:
            entry["reason"] = row["reason"].strip()
        for j, version in enumerate(versions):
            model = masks[row[version]]
            if ref is None:
                score = None
                tile = Image.new("RGB", model.size, "#f3f1ec")
                tile.paste("#87929b", mask=model)
                label = "Unscored"
            else:
                score, tile = compare(ref, model)
                label = f"{score:.2f}%"
            entry[version] = score
            x, y = 135 + 270 * i, 74 + 490 * j
            tile.thumbnail((268, 428), Image.Resampling.LANCZOS)
            board.paste(tile, (x - tile.width // 2, y + 480 - tile.height))
            draw.text((x, y), row["view"], anchor="mt", font=font, fill="#242931")
            draw.text((x, y + 25), f"{version.title()} {label}", anchor="mt",
                      font=font, fill="#242931")
        if "previous" in entry and ref is not None:
            entry["gain_pp"] = entry["current"] - entry["previous"]
        scores.append(entry)
    matched = [r for r in scores if r["current"] is not None]
    summary = {"views": scores, "matched_views": len(matched)}
    for key in versions:
        summary[key] = {
            "mean": mean(r[key] for r in matched),
            "weakest": min(matched, key=lambda r: r[key])["view"],
            "below_75": [r["view"] for r in matched if r[key] < 75],
            "below_80": [r["view"] for r in matched if r[key] < 80],
        }
    if "previous" in summary:
        summary["mean_gain_pp"] = summary["current"]["mean"] - summary["previous"]["mean"]
    draw.text((board.width - 40, 20), f"{len(matched)}/7 matched   Mean {summary['current']['mean']:.2f}%   "
              f"Weakest {summary['current']['weakest']}", font=font, fill="#242931", anchor="rt")
    output.mkdir(parents=True, exist_ok=False)
    for name, image in masks.items():
        image.save(output / name)
    summary["mask_sha256"] = {name: hashlib.sha256(image.tobytes()).hexdigest()
                               for name, image in masks.items()}
    (output / "views.json").write_text(json.dumps(replay, indent=2) + "\n", encoding="utf8")
    board.save(output / "overlay.png")
    (output / "scores.json").write_text(json.dumps(summary, indent=2) + "\n", encoding="utf8")
    return summary


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("manifest", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    report = review(args.manifest, args.output)
    print({**report["current"], "matched_views": report["matched_views"]})
