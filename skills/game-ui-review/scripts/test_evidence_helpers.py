import hashlib
import json
import struct
import subprocess
import sys
import tempfile
import unittest
import zlib
from pathlib import Path

SCRIPTS = Path(__file__).resolve().parent


def make_png(width, height, rgb=(0, 0, 0)):
    def chunk(kind, data):
        body = kind + data
        return struct.pack(">I", len(data)) + body + struct.pack(">I", zlib.crc32(body) & 0xFFFFFFFF)

    ihdr = struct.pack(">IIBBBBB", width, height, 8, 2, 0, 0, 0)
    row = b"\x00" + bytes(rgb) * width
    idat = zlib.compress(row * height)
    return b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", ihdr) + chunk(b"IDAT", idat) + chunk(b"IEND", b"")


def write_manifest(directory, case, rows, reduced_motion=False):
    directory.mkdir(parents=True, exist_ok=True)
    captures = []
    for tag, filename, width, height, rgb in rows:
        png = make_png(width, height, rgb)
        (directory / filename).write_bytes(png)
        captures.append({
            "tag": tag,
            "name": filename,
            "width": width,
            "height": height,
            "bytes": len(png),
            "sha256": hashlib.sha256(png).hexdigest(),
        })
    manifest = directory / "result.json"
    manifest.write_text(json.dumps({
        "case": case,
        "reduced_motion_requested": reduced_motion,
        "captures": captures,
    }), encoding="utf-8")
    return manifest


class GameUiReviewScriptsTests(unittest.TestCase):
    def setUp(self):
        directory = tempfile.TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.root = Path(directory.name)

    def test_live_update_invariants(self):
        path = self.root / "states.json"
        before = {"turn": 1, "entry": "row-5", "position": 12}
        after = {"turn": 2, "entry": "row-5", "position": 12.25}
        cmd = [
            sys.executable, str(SCRIPTS / "check-transition.py"), str(path), str(path),
            "--before-at", "/0", "--after-at", "/1",
            "--changed", "/turn", "--same", "/entry", "--near", "/position", "0.5",
        ]
        for update, expected in [({}, 0), ({"position": 18}, 1), ({"entry": "row-6"}, 1), ({"turn": 1}, 1)]:
            path.write_text(json.dumps([before, {**after, **update}]), encoding="utf-8")
            result = subprocess.run(cmd, capture_output=True, text=True)
            self.assertEqual(result.returncode, expected, result.stderr)

    def test_compare_captures_pairs_matching_and_changed_pngs(self):
        before = write_manifest(self.root / "before", "shop-menu", [
            ("idle", "idle.png", 16, 12, (20, 40, 60)),
            ("menu-open", "menu.png", 16, 12, (20, 40, 60)),
        ])
        after = write_manifest(self.root / "after", "shop-menu", [
            ("idle", "idle.png", 16, 12, (20, 40, 60)),
            ("menu-open", "menu.png", 16, 12, (120, 40, 60)),
        ])
        output = self.root / "review.html"
        cmd = [
            sys.executable, str(SCRIPTS / "compare-captures.py"),
            str(before), str(after), "--crop", "2", "2", "8", "6", "--output", str(output),
        ]
        result = subprocess.run(cmd, capture_output=True, text=True)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn("Paired 2; different PNGs 1; unpaired 0", result.stdout)
        html = output.read_text(encoding="utf-8")
        self.assertIn("identical PNG", html)
        self.assertIn("different PNG", html)
        self.assertIn('viewBox="2 2 8 6"', html)

    def test_compare_captures_rejects_unpaired_and_out_of_bounds_crop(self):
        before = write_manifest(self.root / "before", "shop-menu", [
            ("idle", "idle.png", 16, 12, (20, 40, 60)),
            ("menu-open", "menu.png", 16, 12, (20, 40, 60)),
        ])
        after = write_manifest(self.root / "after", "shop-menu", [
            ("idle", "idle.png", 16, 12, (20, 40, 60)),
        ])
        output = self.root / "unpaired.html"
        unpaired = subprocess.run([
            sys.executable, str(SCRIPTS / "compare-captures.py"),
            str(before), str(after), "--output", str(output),
        ], capture_output=True, text=True)
        self.assertEqual(unpaired.returncode, 1)
        self.assertIn("unpaired 1", unpaired.stdout)

        bad_crop = subprocess.run([
            sys.executable, str(SCRIPTS / "compare-captures.py"),
            str(before), str(after), "--tag", "idle", "--crop", "10", "0", "10", "6",
            "--output", str(self.root / "bad-crop.html"),
        ], capture_output=True, text=True)
        self.assertNotEqual(bad_crop.returncode, 0)
        self.assertIn("Crop exceeds", bad_crop.stderr)


if __name__ == "__main__":
    unittest.main()
