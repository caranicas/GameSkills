import contextlib
import io
import json
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import audit_unreal_shipping as audit  # noqa: E402


def write_project(root: Path) -> None:
    uproject = {
        "FileVersion": 3,
        "EngineAssociation": "5.8",
        "Modules": [
            {"Name": "SampleGame", "Type": "Runtime"},
            {"Name": "SampleGameEditor", "Type": "Editor"},
        ],
    }
    (root / "SampleGame.uproject").write_text(json.dumps(uproject), encoding="utf-8")
    (root / "Config").mkdir(parents=True, exist_ok=True)
    (root / "Source" / "SampleGame").mkdir(parents=True, exist_ok=True)
    (root / "Source" / "SampleGameEditor").mkdir(parents=True, exist_ok=True)
    (root / "Content" / "Art").mkdir(parents=True, exist_ok=True)


class ShippingReadinessAudit(unittest.TestCase):
    def test_clean_project_reports_zero_blockers(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            write_project(root)
            (root / "Config" / "DefaultGame.ini").write_text(
                "[/Script/UnrealEd.ProjectPackagingSettings]\n"
                "+DirectoriesToAlwaysCook=(Path=\"/Game/Art\")\n",
                encoding="utf-8",
            )
            (root / "Config" / "DefaultEngine.ini").write_text(
                "[/Script/EngineSettings.GameMapsSettings]\n"
                "GameDefaultMap=/Game/Maps/Main\n",
                encoding="utf-8",
            )
            (root / "Source" / "SampleGame" / "ArtLoader.cpp").write_text(
                '#include "ArtLoader.h"\n'
                'const TCHAR* AssetPath = TEXT("/Game/Art/T_Banner");\n',
                encoding="utf-8",
            )
            (root / "Source" / "SampleGame" / "GuardedTest.cpp").write_text(
                "#if WITH_DEV_AUTOMATION_TESTS\n"
                "IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGuardedTest, \"Sample.Guarded\", EAutomationTestFlags::EditorContext)\n"
                "#endif\n",
                encoding="utf-8",
            )
            (root / "Source" / "SampleGameEditor" / "EditorTest.cpp").write_text(
                "IMPLEMENT_SIMPLE_AUTOMATION_TEST(FEditorOnlyTest, \"Sample.Editor\", EAutomationTestFlags::EditorContext)\n",
                encoding="utf-8",
            )
            (root / "Content" / "Art" / "T_Banner.uasset").write_bytes(b"\x00" * 2048)

            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                err, blockers = audit.audit(root)

        self.assertEqual((err, blockers), (0, 0))
        text = out.getvalue()
        self.assertIn("1 guarded, 0 UNGUARDED (1 in non-runtime modules)", text)
        self.assertIn("Runtime /Game/ literals outside cook roots: 0", text)
        self.assertIn("Content/Developers/ assets:              0", text)

    def test_flags_blockers_and_warnings(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            write_project(root)
            (root / "Config" / "DefaultGame.ini").write_text(
                "[debug]\n"
                "EnableCheats=true\n",
                encoding="utf-8",
            )
            (root / "Source" / "SampleGame" / "UnguardedTest.cpp").write_text(
                "IMPLEMENT_SIMPLE_AUTOMATION_TEST(FUnguardedTest, \"Sample.Bad\", EAutomationTestFlags::EditorContext)\n",
                encoding="utf-8",
            )
            (root / "Source" / "SampleGame" / "BootSmoke.cpp").write_text(
                '#include "BootSmoke.h"\nvoid RunSmoke() {}\n',
                encoding="utf-8",
            )
            (root / "Source" / "SampleGame" / "Loader.cpp").write_text(
                '#include "Loader.h"\n'
                'void LoadBanner()\n'
                '{\n'
                '    UTexture2D* Tex = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Uncooked/T_Poster"));\n'
                '    checkf(Tex != nullptr, TEXT("Missing banner"));\n'
                '}\n',
                encoding="utf-8",
            )
            dev_dir = root / "Content" / "Developers" / "Sandbox"
            dev_dir.mkdir(parents=True)
            (dev_dir / "T_Temp_wip.uasset").write_bytes(b"\x00" * 512)

            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                err, blockers = audit.audit(root)

        self.assertEqual(err, 0)
        self.assertEqual(blockers, 2)
        text = out.getvalue()
        self.assertIn("[BLOCKER] Source/SampleGame/UnguardedTest.cpp", text)
        self.assertIn("[WARN]    Source/SampleGame/BootSmoke.cpp", text)
        self.assertIn("[WARN]    Source/SampleGame/Loader.cpp:5:", text)
        self.assertIn("Enabled [debug] flags:  ['EnableCheats=true']", text)
        self.assertIn("[CHECK]   /Game/Uncooked/T_Poster (Source/SampleGame/Loader.cpp)", text)
        self.assertIn("[BLOCKER] Developers/Sandbox/T_Temp_wip.uasset", text)

    def test_invalid_project_root_returns_error(self):
        with tempfile.TemporaryDirectory() as temp:
            err_stream = io.StringIO()
            with contextlib.redirect_stderr(err_stream):
                err, blockers = audit.audit(Path(temp))
        self.assertEqual((err, blockers), (2, 0))
        self.assertIn("Valid Unreal project root not found", err_stream.getvalue())


if __name__ == "__main__":
    unittest.main()
