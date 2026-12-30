"""Read-only Unreal Engine Shipping & Content readiness audit.

Usage:
    python audit_unreal_shipping.py [project_root] [--fail-on-blockers]

Checks for Shipping compile blockers (unguarded automation tests in runtime
modules), unguarded smoke/probe runtime files, dynamic LoadObject/IO check()
calls, Config/DefaultGame.ini and Config/DefaultEngine.ini release/cook
settings, and Content/ hygiene (Developers/, bad filenames, WIP copies,
unsmudged Git LFS pointers, tiny uassets, largest assets). Exits 2 on invalid
project_root, 1 when --fail-on-blockers is set and blockers exist, and 0
otherwise.
"""
from __future__ import annotations

import argparse
from collections import defaultdict
import json
import pathlib
import re
import sys

SKIP_DIR_PARTS = {"generated", "intermediate", "thirdparty"}
NON_RUNTIME_MODULE_TYPES = {
    "Editor",
    "EditorNoCommandlet",
    "EditorAndProgram",
    "Developer",
    "DeveloperTool",
    "UncookedOnly",
    "Program",
}
GIT_LFS_POINTER_PREFIX = b"version https://git-lfs.github.com/spec/v1"
GIT_LFS_POINTER_MAX_BYTES = 1024


def is_git_lfs_pointer(path: pathlib.Path, size: int | None = None) -> bool:
    """Return True when path is a small file starting with the Git LFS pointer header."""
    if size is None:
        try:
            size = path.stat().st_size
        except OSError:
            return False
    if size < len(GIT_LFS_POINTER_PREFIX) or size >= GIT_LFS_POINTER_MAX_BYTES:
        return False
    try:
        with path.open("rb") as handle:
            head = handle.read(len(GIT_LFS_POINTER_PREFIX))
    except OSError:
        return False
    return head == GIT_LFS_POINTER_PREFIX


def is_skipped_path(rel_path: pathlib.Path) -> bool:
    return any(part.lower() in SKIP_DIR_PARTS for part in rel_path.parts)


def is_test_or_diag(rel_path: pathlib.Path) -> bool:
    if any(part.lower() == "tests" for part in rel_path.parts):
        return True
    return any(tok in rel_path.stem for tok in ("Test", "Smoke", "Probe"))


def normalize_game_path(path: str) -> str:
    cleaned = path.strip().strip('"').strip("'")
    # Strip UE object suffix (/Game/Dir/Asset.Asset or /Game/Maps/Map.umap)
    if cleaned.lower().endswith(".umap"):
        cleaned = cleaned[:-5]
    elif cleaned.lower().endswith(".uasset"):
        cleaned = cleaned[:-7]
    else:
        cleaned = cleaned.split(".", 1)[0]
    return cleaned.rstrip("/")


def parse_ini_values(path: pathlib.Path, key: str) -> list[str]:
    """Parse Unreal INI values for key, honoring +, -, !, and plain assignment."""
    if not path.is_file():
        return []
    out: list[str] = []
    for line in path.read_text(encoding="utf-8-sig", errors="replace").splitlines():
        s = line.strip()
        if not s or s.startswith(";") or s.startswith("#") or s.startswith("[") or "=" not in s:
            continue
        raw_k, raw_v = s.split("=", 1)
        raw_k = raw_k.strip()
        val = raw_v.strip()
        if not raw_k:
            continue
        op = raw_k[0] if raw_k[0] in "+-!." else ""
        clean_k = raw_k[1:].strip() if op else raw_k
        if clean_k != key:
            continue
        if op == "!":
            out.clear()
        elif op == "-":
            out = [existing for existing in out if existing != val]
        elif op in ("+", "."):
            out.append(val)
        else:
            out = [val]
    return out


def parse_debug_section_flags(path: pathlib.Path) -> list[str]:
    """Return enabled keys under any [debug] section in an INI file."""
    if not path.is_file():
        return []
    enabled: list[str] = []
    in_debug = False
    for line in path.read_text(encoding="utf-8-sig", errors="replace").splitlines():
        s = line.strip()
        if not s or s.startswith(";") or s.startswith("#"):
            continue
        if s.startswith("[") and s.endswith("]"):
            in_debug = s[1:-1].strip().lower() == "debug"
            continue
        if in_debug and "=" in s:
            k, v = (part.strip() for part in s.split("=", 1))
            if v.lower() in {"true", "1", "yes"}:
                enabled.append(f"{k}={v}")
    return enabled


def extract_game_paths_from_ini(values: list[str]) -> list[str]:
    paths: list[str] = []
    for v in values:
        # Match quoted "/Game/..." or unquoted /Game/... up to whitespace/quote/comma/paren
        for m in re.finditer(r'"(/Game/[^"]+)"|(/Game/[^\s"\',)]+)', v):
            raw = m.group(1) or m.group(2)
            norm = normalize_game_path(raw)
            if norm and norm not in paths:
                paths.append(norm)
    return paths


def load_module_types(root: pathlib.Path) -> dict[str, str]:
    uprojects = sorted(root.glob("*.uproject"))
    if not uprojects:
        return {}
    data = json.loads(uprojects[0].read_text(encoding="utf-8-sig", errors="replace"))
    out: dict[str, str] = {}
    for mod in data.get("Modules", []):
        name = mod.get("Name")
        if name:
            out[name] = mod.get("Type", "Runtime")
    return out


def audit(root: pathlib.Path) -> tuple[int, int]:
    """Return (exit_status_if_error_else_0, blocker_count)."""
    root = root.expanduser().resolve()
    source = root / "Source"
    content = root / "Content"
    uprojects = sorted(root.glob("*.uproject"))
    if not root.is_dir() or (not source.is_dir() and not content.is_dir() and not uprojects):
        print(f"ERROR: Valid Unreal project root not found at {root}", file=sys.stderr)
        return 2, 0

    try:
        module_types = load_module_types(root)
    except json.JSONDecodeError as exc:
        print(f"ERROR: Failed to parse {uprojects[0].name}: {exc}", file=sys.stderr)
        return 2, 0

    default_game = root / "Config" / "DefaultGame.ini"
    default_engine = root / "Config" / "DefaultEngine.ini"
    blockers = 0

    print(f"=== Unreal Shipping Readiness Audit: {root} ===")
    if module_types:
        print(f"Modules: {sorted(module_types.items())}")

    # 1. Automation test & smoke Shipping guards (runtime modules only)
    unguarded_tests: list[str] = []
    guarded_tests = 0
    non_runtime_tests = 0
    unguarded_smoke: list[str] = []
    guarded_smoke = 0
    risky_checks: list[str] = []

    if source.is_dir():
        for p in sorted(source.rglob("*")):
            if p.suffix.lower() not in {".cpp", ".inl"} or not p.is_file():
                continue
            rel_source = p.relative_to(source)
            if is_skipped_path(rel_source):
                continue
            mod = rel_source.parts[0]
            is_runtime_mod = module_types.get(mod, "Runtime") not in NON_RUNTIME_MODULE_TYPES
            rel = str(p.relative_to(root)).replace("\\", "/")
            text = p.read_text(encoding="utf-8-sig", errors="replace")

            if p.suffix.lower() == ".cpp":
                if "IMPLEMENT_SIMPLE_AUTOMATION_TEST" in text or "IMPLEMENT_COMPLEX_AUTOMATION_TEST" in text:
                    if not is_runtime_mod:
                        non_runtime_tests += 1
                    elif "WITH_DEV_AUTOMATION_TESTS" in text or "WITH_AUTOMATION_TESTS" in text:
                        guarded_tests += 1
                    else:
                        unguarded_tests.append(rel)

                if (
                    is_runtime_mod
                    and ("Smoke" in p.stem or "Probe" in p.stem)
                    and "Test" not in p.stem
                    and not any(part.lower() == "tests" for part in rel_source.parts)
                ):
                    if any(g in text for g in ("UE_BUILD_SHIPPING", "WITH_DEV_AUTOMATION_TESTS", "WITH_EDITOR")):
                        guarded_smoke += 1
                    else:
                        unguarded_smoke.append(rel)

            if is_runtime_mod and not is_test_or_diag(rel_source):
                lines = text.splitlines()
                for idx, line in enumerate(lines):
                    if re.search(r"\bcheck(f)?\s*\(", line) and "IsInGameThread" not in line:
                        window = "\n".join(lines[max(0, idx - 3) : idx + 1])
                        if re.search(r"\b(LoadObject|StaticLoadObject|LoadClass|LoadFileTo)\b", window):
                            risky_checks.append(f"{rel}:{idx + 1}: {line.strip()}")

    print("\n=== 1. Shipping Compile & Strip Guards ===")
    print(
        f"  Automation tests (runtime modules): {guarded_tests} guarded, {len(unguarded_tests)} UNGUARDED"
        f" ({non_runtime_tests} in non-runtime modules)"
    )
    for item in unguarded_tests:
        print(f"    [BLOCKER] {item}")
        blockers += 1
    print(f"  Smoke/Probe .cpp (runtime modules): {guarded_smoke} guarded, {len(unguarded_smoke)} UNGUARDED")
    for item in unguarded_smoke:
        print(f"    [WARN]    {item}")
    print(f"  check/checkf on dynamic load/IO:    {len(risky_checks)}")
    for item in risky_checks:
        print(f"    [WARN]    {item}")

    # 2. Config/DefaultGame.ini & DefaultEngine.ini release checks & cooked path coverage
    print("\n=== 2. Config & Cook Coverage ===")
    build_cfg = parse_ini_values(default_game, "BuildConfiguration")
    proj_ver = parse_ini_values(default_game, "ProjectVersion")
    cook_all = parse_ini_values(default_game, "bCookAll")
    debug_flags = parse_debug_section_flags(default_game) + parse_debug_section_flags(default_engine)
    default_maps = extract_game_paths_from_ini(parse_ini_values(default_engine, "GameDefaultMap"))
    always_cook = extract_game_paths_from_ini(
        parse_ini_values(default_game, "DirectoriesToAlwaysCook")
        + parse_ini_values(default_game, "MapsToCook")
    )
    cook_roots = list(dict.fromkeys(always_cook + default_maps))
    print(f"  BuildConfiguration:     {build_cfg or ['<default>']}")
    print(f"  ProjectVersion:         {proj_ver or ['<unset>']}")
    print(f"  bCookAll:               {cook_all or ['<default>']}")
    print(f"  Enabled [debug] flags:  {debug_flags or ['none']}")
    print(f"  GameDefaultMap:         {default_maps or ['<unset>']}")
    print(f"  Explicit cook roots ({len(cook_roots)}): {cook_roots}")

    outside_cook: list[tuple[str, str]] = []
    if source.is_dir() and not any(v.lower() == "true" for v in cook_all):
        seen_paths: dict[str, str] = {}
        for p in sorted(source.rglob("*")):
            if p.suffix.lower() not in {".h", ".cpp", ".inl"} or not p.is_file():
                continue
            rel_source = p.relative_to(source)
            if is_skipped_path(rel_source) or is_test_or_diag(rel_source):
                continue
            mod = rel_source.parts[0]
            if module_types.get(mod, "Runtime") in NON_RUNTIME_MODULE_TYPES:
                continue
            rel = str(p.relative_to(root)).replace("\\", "/")
            text = p.read_text(encoding="utf-8-sig", errors="replace")
            for m in re.finditer(r'TEXT\("(/Game/[^"]+)"\)', text):
                seen_paths.setdefault(m.group(1), rel)
        for gp, rel in sorted(seen_paths.items()):
            clean = normalize_game_path(gp)
            if not any(clean == c or clean.startswith(c + "/") for c in cook_roots):
                outside_cook.append((gp, rel))
    print(f"  Runtime /Game/ literals outside cook roots: {len(outside_cook)}")
    for gp, rel in outside_cook[:15]:
        print(f"    [CHECK]   {gp} ({rel})")

    # 3. Content hygiene
    print("\n=== 3. Content Hygiene ===")
    if not content.is_dir():
        print("  No Content/ directory found.")
        return 0, blockers

    assets = [
        p
        for p in list(content.rglob("*.uasset")) + list(content.rglob("*.umap"))
        if p.is_file()
    ]
    by_top: dict[str, list[int]] = defaultdict(lambda: [0, 0])
    sizes: list[tuple[int, str]] = []
    dev_assets: list[str] = []
    bad_chars: list[str] = []
    wip_names: list[str] = []
    lfs_pointers: list[str] = []
    tiny_stubs: list[tuple[int, str]] = []

    for p in assets:
        rel = str(p.relative_to(content)).replace("\\", "/")
        top = p.relative_to(content).parts[0]
        sz = p.stat().st_size
        lfs_pointer = is_git_lfs_pointer(p, sz)
        by_top[top][0] += 1
        by_top[top][1] += sz
        sizes.append((sz, rel))
        if lfs_pointer:
            lfs_pointers.append(rel)
        if top == "Developers":
            dev_assets.append(rel)
        if " " in rel or not re.match(r"^[A-Za-z0-9_/.-]+$", rel):
            bad_chars.append(rel)
        if re.search(r"(^|_)(copy|temp|tmp|old|wip|backup|untitled|newasset|test)(_|\d|$)", p.stem, re.I):
            wip_names.append(rel)
        if sz < 1600 and p.suffix.lower() == ".uasset" and not lfs_pointer:
            tiny_stubs.append((sz, rel))

    total_mb = sum(sz for _, sz in by_top.values()) / (1024 * 1024)
    print(f"  Total assets: {len(assets)} ({total_mb:.1f} MB)")
    for top, (cnt, sz) in sorted(by_top.items(), key=lambda kv: -kv[1][1]):
        print(f"    {top:20s}: {cnt:4d} files, {sz / (1024 * 1024):7.1f} MB")

    print(f"  Content/Developers/ assets:              {len(dev_assets)}")
    for item in dev_assets[:15]:
        print(f"    [BLOCKER] {item}")
    print(f"  Paths with spaces / non-ASCII chars:     {len(bad_chars)}")
    for item in bad_chars[:15]:
        print(f"    [WARN]    {item}")
    print(f"  Temp/Copy/WIP/Test-named assets:         {len(wip_names)}")
    for item in wip_names[:15]:
        print(f"    [WARN]    {item}")
    print(f"  Unsmudged Git LFS pointer assets:        {len(lfs_pointers)}")
    if lfs_pointers:
        print(
            "    [NOTE]    Content size and redirector checks require smudged LFS assets"
            " (run git lfs pull)."
        )
    print(f"  Tiny .uasset (<1.6 KB, redirector risk): {len(tiny_stubs)}")
    for sz, rel in sorted(tiny_stubs)[:15]:
        print(f"    [CHECK]   {sz:5d} B  {rel}")
    if sizes:
        print("  Top 8 largest assets:")
        for sz, rel in sorted(sizes, reverse=True)[:8]:
            print(f"    {sz / (1024 * 1024):6.2f} MB  {rel}")

    if dev_assets:
        blockers += len(dev_assets)

    return 0, blockers


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("project_root", nargs="?", default=".", help="Unreal project root directory")
    parser.add_argument("--fail-on-blockers", action="store_true", help="Exit 1 if Shipping blockers exist")
    args = parser.parse_args()
    err, blockers = audit(pathlib.Path(args.project_root))
    if err:
        return err
    return 1 if (args.fail_on_blockers and blockers > 0) else 0


if __name__ == "__main__":
    sys.exit(main())
