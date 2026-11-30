"""Create a matched reference/baseline/candidate board from saved Blender sculpts."""
import argparse
import hashlib
import json
import math
import shutil
import subprocess
from pathlib import Path
from tempfile import TemporaryDirectory

from PIL import Image, ImageDraw, ImageFont, ImageOps


def file_hash(path):
    with path.open("rb") as source:
        return hashlib.file_digest(source, "sha256").hexdigest()


def validate(recipe, reference, overrides=None):
    pixels = recipe.get("pixels", 480)
    if type(pixels) is not int or pixels <= 0 or not recipe["views"]:
        raise ValueError("Supply a positive pixel size and at least one view")
    for view in recipe["views"]:
        focus = view["focus"]
        if len(focus) != 3 or not all(map(math.isfinite, focus)):
            raise ValueError("Each focus must contain three finite world coordinates")
        if not all(map(math.isfinite, [view["scale"], view["angle"], view.get("light_angle", 0), view.get("elevation", 0)])) or view["scale"] <= 0:
            raise ValueError("Use finite angles and a positive orthographic scale")
        left, top, right, bottom = view["crop"]
        image = (overrides or {}).get(view.get("reference"), reference)
        if not (0 <= left < right <= image.width and 0 <= top < bottom <= image.height):
            raise ValueError(f"Reference crop outside the image for {view['label']}")


def make_board(recipe, reference, captures, destination, overrides=None):
    size = recipe.get("pixels", 480)
    label_height = max(28, size // 13)
    font = ImageFont.load_default(size=max(14, size // 24))
    board = Image.new("RGB", (3 * size, len(recipe["views"]) * (size + label_height)), "#282726")
    draw = ImageDraw.Draw(board)
    for index, view in enumerate(recipe["views"]):
        top = index * (size + label_height)
        source = (overrides or {}).get(view.get("reference"), reference)
        images = [source.crop(view["crop"])]
        for role in ("baseline", "candidate"):
            with Image.open(captures / role / f"{index:02}.png") as img:
                images.append(img.convert("RGB"))
        for column, (label, img) in enumerate(zip(("Reference", "Previous", "Candidate"), images)):
            tile = ImageOps.contain(img, (size, size), Image.Resampling.LANCZOS)
            x = column * size
            title = f"{view['label']} / {label}"
            if draw.textlength(title, font=font) > size - 12:
                # Keep column roles legible when the board is viewed at thumbnail size.
                short_font = ImageFont.load_default(size=max(8, label_height // 2 - 2))
                view_label = view["label"]
                while view_label and draw.textlength(view_label, font=short_font) > size - 12:
                    view_label = view_label[:-1]
                draw.text((x + 6, top), view_label, fill="white", font=short_font)
                draw.text((x + 6, top + label_height // 2), label, fill="white", font=short_font)
            else:
                draw.text((x + 6, top + 3), title, fill="white", font=font)
            board.paste(tile, (x + (size - tile.width) // 2, top + label_height + (size - tile.height) // 2))
    board.save(destination, "PNG")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("recipe", type=Path)
    parser.add_argument("output", type=Path, help="New PNG comparison board")
    parser.add_argument("--blender", default="blender", help="Blender executable")
    args = parser.parse_args()
    recipe_file = args.recipe.resolve()
    recipe = json.loads(recipe_file.read_text(encoding="utf-8-sig"))
    inputs = {name: (recipe_file.parent / recipe[name]).resolve(strict=True)
              for name in ("baseline", "candidate", "reference")}
    output = args.output.resolve()
    if output.suffix.lower() != ".png" or output.exists():
        parser.error("Choose a new .png output path")
    captures_script = Path(__file__).with_name("capture_views.py")
    before = {role: file_hash(inputs[role]) for role in ("baseline", "candidate")}
    with Image.open(inputs["reference"]) as source:
        reference = source.convert("RGB")
    overrides = {}
    for view in recipe["views"]:
        name = view.get("reference")
        if name is not None and name not in overrides:
            with Image.open(recipe_file.parent / name) as source:
                overrides[name] = source.convert("RGB")
    validate(recipe, reference, overrides)
    output.parent.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(dir=output.parent) as temp:
        work = Path(temp)
        for role in ("baseline", "candidate"):
            folder = work / role
            folder.mkdir()
            subprocess.run([args.blender, "--background", "--factory-startup", "--disable-autoexec",
                            str(inputs[role]), "--python-exit-code", "1", "--python", str(captures_script),
                            "--", str(recipe_file), str(folder)], check=True)
            if file_hash(inputs[role]) != before[role]:
                raise RuntimeError(f"{role} changed during review")
        rendered = work / "board.png"
        make_board(recipe, reference, work, rendered, overrides)
        # Exclusive creation also protects an output created during a concurrent run.
        with output.open("xb") as dest, rendered.open("rb") as src:
            shutil.copyfileobj(src, dest)
    print(output)


if __name__ == "__main__":
    main()
