import json
import os
import sys
import unittest
from pathlib import Path
from tempfile import TemporaryDirectory

from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
import silhouette_overlays


def write_mask(path, mode="L", box=(8, 8, 24, 24)):
    if mode == "RGBA":
        image = Image.new("RGBA", (32, 32), (0, 0, 0, 0))
        image.paste((200, 100, 50, 255), box)
    elif mode == "LA":
        image = Image.new("LA", (32, 32), (255, 0))
        image.paste((10, 255), box)
    else:
        image = Image.new("L", (32, 32), 0)
        image.paste(255, box)
    image.save(path)


class SilhouetteOverlaysTest(unittest.TestCase):
    def test_alpha_takes_precedence_over_luminance(self):
        with TemporaryDirectory() as temp:
            path = Path(temp) / "la_mask.png"
            # Bright transparent background with dark opaque foreground must read alpha first.
            write_mask(path, mode="LA", box=(10, 10, 22, 22))
            result = silhouette_overlays.mask(path)
            self.assertEqual(result.getbbox(), (10, 10, 22, 22))

    def test_reused_reference_is_rejected_including_hardlink(self):
        with TemporaryDirectory() as temp:
            root = Path(temp)
            ref = root / "ref_front.png"
            ref_link = root / "ref_alias.png"
            write_mask(ref, mode="RGBA")
            os.link(ref, ref_link)
            model = root / "model.png"
            write_mask(model, mode="RGBA")

            views = [
                {"view": "Front", "reference": ref.name, "current": model.name},
                {"view": "Front 3/4", "reference": ref_link.name, "current": model.name},
                {"view": "Profile", "reference": None, "reason": "No drawing", "current": model.name},
                {"view": "Rear 3/4", "reference": None, "reason": "No drawing", "current": model.name},
                {"view": "Back", "reference": None, "reason": "No drawing", "current": model.name},
                {"view": "Opp profile", "reference": None, "reason": "No drawing", "current": model.name},
                {"view": "Opp 3/4", "reference": None, "reason": "No drawing", "current": model.name},
            ]
            manifest = root / "views.json"
            manifest.write_text(json.dumps(views), encoding="utf-8")
            with self.assertRaisesRegex(ValueError, "Reference drawing reused"):
                silhouette_overlays.review(manifest, root / "out")

    def test_review_and_replay_produce_identical_scores(self):
        with TemporaryDirectory() as temp:
            root = Path(temp)
            ref_front = root / "ref_front.png"
            ref_side = root / "ref_side.png"
            model_front = root / "model_front.png"
            model_side = root / "model_side.png"
            write_mask(ref_front, mode="RGBA", box=(8, 8, 24, 24))
            write_mask(ref_side, mode="L", box=(10, 6, 22, 26))
            write_mask(model_front, mode="RGBA", box=(8, 8, 24, 24))
            write_mask(model_side, mode="RGBA", box=(10, 8, 22, 24))

            views = [
                {"view": "Front", "reference": ref_front.name, "current": model_front.name},
                {"view": "Front 3/4", "reference": None, "reason": "No drawing", "current": model_front.name},
                {"view": "Profile", "reference": ref_side.name, "current": model_side.name},
                {"view": "Rear 3/4", "reference": None, "reason": "No drawing", "current": model_front.name},
                {"view": "Back", "reference": None, "reason": "No drawing", "current": model_front.name},
                {"view": "Opp profile", "reference": None, "reason": "No drawing", "current": model_front.name},
                {"view": "Opp 3/4", "reference": None, "reason": "No drawing", "current": model_front.name},
            ]
            manifest = root / "views.json"
            manifest.write_text(json.dumps(views), encoding="utf-8")
            first = silhouette_overlays.review(manifest, root / "review")
            second = silhouette_overlays.review(root / "review/views.json", root / "replay")
            self.assertEqual(first["matched_views"], 2)
            self.assertEqual(first["current"], second["current"])
            self.assertEqual(first["mask_sha256"], second["mask_sha256"])
