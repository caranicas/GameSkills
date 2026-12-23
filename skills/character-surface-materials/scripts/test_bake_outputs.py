import sys
import unittest
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from tempfile import TemporaryDirectory
from threading import Barrier

sys.path.insert(0, str(Path(__file__).resolve().parent))
from bake_outputs import publish_maps


class BakeOutputsTest(unittest.TestCase):
    def test_two_bakes_choose_the_same_names(self):
        with TemporaryDirectory() as temp:
            root = Path(temp)
            destinations = [root / "color.png", root / "roughness.png"]
            ready = Barrier(2)

            def bake(name):
                staging = root / name
                staging.mkdir()
                for output in destinations:
                    (staging / output.name).write_bytes(name.encode())
                ready.wait(timeout=10)
                try:
                    publish_maps(staging, destinations)
                except OSError as error:
                    self.assertIsInstance(error.__cause__, FileExistsError)
                    return None
                return name

            with ThreadPoolExecutor(max_workers=2) as workers:
                winners = [name for name in workers.map(bake, ("first", "second")) if name]
            self.assertEqual(len(winners), 1)
            for output in destinations:
                self.assertEqual(output.read_bytes(), winners[0].encode())

    def test_late_collision_reports_only_maps_this_bake_published(self):
        with TemporaryDirectory() as temp:
            root = Path(temp)
            staging = root / "staged"
            staging.mkdir()
            outputs = [root / name for name in ("color.png", "metallic.png", "roughness.png")]
            for output in outputs:
                (staging / output.name).write_bytes(b"complete baked pixels")
            outputs[1].write_bytes(b"existing pixels")
            with self.assertRaisesRegex(OSError, r"Maps published by this bake: color\.png\."):
                publish_maps(staging, outputs)
            self.assertEqual(outputs[0].read_bytes(), b"complete baked pixels")
            self.assertEqual(outputs[1].read_bytes(), b"existing pixels")
            self.assertFalse(outputs[2].exists())
