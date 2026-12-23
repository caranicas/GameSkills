import contextlib
import io
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import audit_unreal_cpp as audit  # noqa: E402

POSITIVE = """#include "Catalog.h"
void UCatalog::Load(const TArray<FString>& Paths)
{
    FString Json;
    FFileHelper::LoadFileToString(Json, *Path);
    TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(Json);
    FJsonSerializer::Deserialize(Reader, Root);
    UTexture2D* Art = FImageUtils::ImportFileAsTexture2D(Path);
    for (const FString& Item : Paths)
    {
        UStaticMesh* Mesh = LoadObject<UStaticMesh>(nullptr, *Item);
    }
    while (Next())
        StaticLoadObject(UMaterial::StaticClass(), nullptr, *Item);
}
"""

NEGATIVE = """#include "Catalog.h"
// for (auto& X : Y) LoadObject<UStaticMesh>(nullptr, *X);  FImageUtils::DecompressImage
void UCatalog::Load(const TArray<FString>& Paths)
{
    TArray<uint8> Bytes;
    FFileHelper::LoadFileToArray(Bytes, *Path);
    for (const FString& Item : Paths)
    {
        Count += Item.Len();
    }
    UStaticMesh* Mesh = LoadObject<UStaticMesh>(nullptr, *DefaultPath);
    const FString Help = TEXT("for FImageUtils::DecompressImage");
    UStaticMesh* Standalone = LoadObject<UStaticMesh>(nullptr, *DefaultPath);
    for (auto* Item : Gather(LoadObject<UStaticMesh>(nullptr, *DefaultPath)))
    {
        Visit(Item);
    }
    ForEachItem([](int32 Value) { return Value; });
}
"""


class LoadHotspotScan(unittest.TestCase):
    def scan(self, text):
        return audit.scan_load_hotspots(text)

    def test_reports_known_patterns(self):
        found = self.scan(POSITIVE)
        self.assertEqual(found["json_file_load"], [5])
        self.assertEqual(found["image_decode"], [8])
        self.assertEqual(found["load_object_in_loop"], [11, 14])

    def test_ignores_comments_unparsed_loads_and_loads_outside_loops(self):
        self.assertEqual(self.scan(NEGATIVE), {"json_file_load": [], "image_decode": [], "load_object_in_loop": []})

    def test_report_is_informational(self):
        with tempfile.TemporaryDirectory() as temp:
            module = Path(temp, "Source", "Game")
            module.mkdir(parents=True)
            (module / "Catalog.cpp").write_text(POSITIVE, encoding="utf-8")
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                status = audit.audit(Path(temp), False, None)
        self.assertEqual(status, 0)
        text = out.getvalue()
        self.assertIn("load_object_in_loop: Source/Game/Catalog.cpp:11", text)
        self.assertRegex(text, r"File load \+ JSON parse in runtime source:\s+1")


if __name__ == "__main__":
    unittest.main()
