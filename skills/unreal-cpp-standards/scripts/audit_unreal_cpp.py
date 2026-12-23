"""Read-only Unreal Engine C++ standards & convention audit.

Usage:
    python audit_unreal_cpp.py [project_root] [--check-format] [--clang-format PATH] [--fail-on-critical]

Inspects Source/, *.uproject, and .clang-format for common Unreal Engine 5 C++
convention and maintainability issues. Exits 2 on invalid project_root or
clang-format execution failure, 1 when --fail-on-critical is set and critical
findings exist, and 0 otherwise.
"""
from __future__ import annotations

import argparse
import json
import pathlib
import re
import shutil
import subprocess
import sys
import sysconfig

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

RAW_UOBJ_FIELD_RE = re.compile(
    r"^\s*(?:const\s+|class\s+|mutable\s+)*(?:U[A-Z]\w*|A[A-Z]\w*)\s*(?:const\s+)?\*\s*(\w+)\s*(?:=|;|\[|\{)"
)
TOBJECTPTR_FIELD_RE = re.compile(
    r"^\s*(?:mutable\s+)?TObjectPtr\s*<\s*(?:const\s+|class\s+)?(?:U[A-Z]\w*|A[A-Z]\w*)\s*>\s*(\w+)\s*(?:=|;|\[|\{)"
)
FILE_LOAD_RE = re.compile(r"\bFFileHelper\s*::\s*LoadFileTo(?:String|Array)\b")
JSON_PARSE_RE = re.compile(
    r"\bFJsonSerializer\s*::\s*Deserialize\b|\bFJsonObjectConverter\s*::\s*JsonObjectStringToUStruct\b"
)
IMAGE_DECODE_RE = re.compile(
    r"\bFImageUtils\s*::\s*(?:DecompressImage|ImportBufferAsTexture2D|ImportFileAsTexture2D)\b"
)
LOAD_OBJECT_CALL_RE = re.compile(r"\b(?:LoadObject|StaticLoadObject)\s*[<(]")
LOOP_KEYWORD_RE = re.compile(r"\b(?:for|while|do)\b")
JSON_AFTER_LOAD_WINDOW = 40


def is_skipped_path(rel_path: pathlib.Path) -> bool:
    return any(part.lower() in SKIP_DIR_PARTS for part in rel_path.parts)


def is_test_or_diag(rel_path: pathlib.Path) -> bool:
    if any(part.lower() == "tests" for part in rel_path.parts):
        return True
    return any(tok in rel_path.stem for tok in ("Test", "Smoke", "Probe"))


def find_clang_format(explicit: str | None) -> str | None:
    if explicit:
        resolved = pathlib.Path(explicit).expanduser().resolve()
        return str(resolved) if resolved.is_file() else None
    user_scripts = sysconfig.get_path("scripts", scheme=sysconfig.get_preferred_scheme("user"))
    return shutil.which("clang-format") or shutil.which("clang-format", path=user_scripts)


def strip_comments_preserving_lines(text: str, *, mask_literals: bool = False) -> list[str]:
    """Mask comments and optionally quoted literals without changing source line numbers."""
    out: list[str] = []
    i = 0
    n = len(text)
    in_block = False
    in_str: str | None = None
    while i < n:
        ch = text[i]
        nxt = text[i + 1] if i + 1 < n else ""
        if in_block:
            if ch == "*" and nxt == "/":
                out.append("  ")
                i += 2
                in_block = False
            elif ch == "\n":
                out.append("\n")
                i += 1
            else:
                out.append(" ")
                i += 1
        elif in_str is not None:
            out.append(" " if mask_literals and ch != "\n" else ch)
            if ch == "\\" and i + 1 < n:
                out.append(" " if mask_literals and nxt != "\n" else nxt)
                i += 2
            else:
                if ch == in_str:
                    in_str = None
                i += 1
        else:
            if ch == "/" and nxt == "/":
                while i < n and text[i] != "\n":
                    out.append(" ")
                    i += 1
            elif ch == "/" and nxt == "*":
                out.append("  ")
                i += 2
                in_block = True
            elif ch in ('"', "'"):
                in_str = ch
                out.append(" " if mask_literals else ch)
                i += 1
            else:
                out.append(ch)
                i += 1
    return "".join(out).splitlines()


def has_adjacent_uproperty(code_lines: list[str], idx: int) -> bool:
    """Return True only if UPROPERTY(...) immediately precedes declaration at idx."""
    j = idx - 1
    paren_depth = 0
    while j >= 0:
        s = code_lines[j].strip()
        if not s:
            j -= 1
            continue
        if "UPROPERTY" in s:
            return True
        if s.startswith("#"):
            j -= 1
            continue
        # Stop at prior declaration, block boundary, access specifier, or macro body.
        if (
            ";" in s
            or "{" in s
            or "}" in s
            or re.match(r"^(?:public|private|protected)\s*:", s)
            or "GENERATED_BODY" in s
            or "GENERATED_UCLASS_BODY" in s
            or "UFUNCTION" in s
        ):
            return False
        # Allow multi-line UPROPERTY(...) specifiers above the field.
        paren_depth += s.count(")") - s.count("(")
        if paren_depth <= 0 and not s.startswith("[["):
            return False
        j -= 1
    return False


def scan_uclass_unguarded_pointers(raw_lines: list[str], code_lines: list[str], rel: str) -> list[str]:
    """Find raw U*/A* pointers or TObjectPtr<U*/A*> fields inside UCLASS bodies without adjacent UPROPERTY."""
    findings: list[str] = []
    depth = 0
    pending_uclass = False
    uclass_depth: int | None = None

    for idx, code in enumerate(code_lines):
        stripped = code.strip()
        if uclass_depth is None and re.search(r"\bUCLASS\s*\(", stripped):
            pending_uclass = True

        # Check field declarations only at the direct UCLASS body depth (skip inline method bodies).
        if uclass_depth is not None and depth == uclass_depth and "(" not in stripped.split("=")[0]:
            if RAW_UOBJ_FIELD_RE.match(code) or TOBJECTPTR_FIELD_RE.match(code):
                if not has_adjacent_uproperty(code_lines, idx):
                    findings.append(f"{rel}:{idx + 1}: {raw_lines[idx].strip()}")

        for ch in code:
            if ch == "{":
                depth += 1
                if pending_uclass and uclass_depth is None:
                    uclass_depth = depth
                    pending_uclass = False
            elif ch == "}":
                if uclass_depth is not None and depth == uclass_depth:
                    uclass_depth = None
                depth = max(0, depth - 1)
            elif ch == ";" and pending_uclass and uclass_depth is None:
                # Forward declaration after UCLASS (unlikely) cancels pending state.
                pending_uclass = False
    return findings


def scan_load_hotspots(text: str) -> dict[str, list[int]]:
    """Return 1-based lines worth a look when measuring load time (informational, not failures).

    - json_file_load: FFileHelper::LoadFileToString/Array followed within a few lines by JSON parsing.
    - image_decode: runtime PNG/JPG decode through FImageUtils.
    - load_object_in_loop: Load calls in braced or simple unbraced loop bodies.
    """
    code_lines = strip_comments_preserving_lines(text, mask_literals=True)
    json_lines = [i for i, line in enumerate(code_lines) if JSON_PARSE_RE.search(line)]
    found: dict[str, list[int]] = {"json_file_load": [], "image_decode": [], "load_object_in_loop": []}
    for i, line in enumerate(code_lines):
        if FILE_LOAD_RE.search(line) and any(i <= j <= i + JSON_AFTER_LOAD_WINDOW for j in json_lines):
            found["json_file_load"].append(i + 1)
        if IMAGE_DECODE_RE.search(line):
            found["image_decode"].append(i + 1)

    depth = 0
    paren = 0
    loop_depths: list[int] = []
    header_paren: int | None = None  # paren depth that closes the pending loop header
    single_body = False  # header closed, waiting for '{' or a single statement
    for i, line in enumerate(code_lines):
        events = [(m.start(), "loop", m.group(0)) for m in LOOP_KEYWORD_RE.finditer(line)]
        events += [(m.start(), "load", "") for m in LOAD_OBJECT_CALL_RE.finditer(line)]
        events += [(k, "ch", ch) for k, ch in enumerate(line) if ch in "{}();"]
        hit = False
        for _, kind, value in sorted(events, key=lambda e: e[0]):
            if kind == "loop":
                if value == "do":
                    single_body = True
                elif header_paren is None and not single_body:
                    header_paren = paren
            elif kind == "load":
                if loop_depths or single_body:
                    hit = True
            elif value == "(":
                paren += 1
            elif value == ")":
                paren = max(0, paren - 1)
                if header_paren is not None and paren == header_paren:
                    header_paren = None
                    single_body = True
            elif value == "{":
                depth += 1
                if single_body:
                    loop_depths.append(depth)
                    single_body = False
            elif value == "}":
                if loop_depths and loop_depths[-1] == depth:
                    loop_depths.pop()
                depth = max(0, depth - 1)
            elif value == ";" and single_body and paren == 0:
                single_body = False
        if hit:
            found["load_object_in_loop"].append(i + 1)
    return found


def audit(root: pathlib.Path, check_format: bool, clang_format_arg: str | None) -> int:
    root = root.expanduser().resolve()
    source = root / "Source"
    if not root.is_dir() or not source.is_dir():
        print(f"ERROR: Valid Unreal project Source/ directory not found under {root}", file=sys.stderr)
        return 2

    uprojects = sorted(root.glob("*.uproject"))
    module_types: dict[str, str] = {}
    print(f"=== Unreal C++ Standards Audit: {root} ===")
    if uprojects:
        try:
            data = json.loads(uprojects[0].read_text(encoding="utf-8-sig", errors="replace"))
        except json.JSONDecodeError as exc:
            print(f"ERROR: Failed to parse {uprojects[0].name}: {exc}", file=sys.stderr)
            return 2
        mods = []
        for m in data.get("Modules", []):
            name = m.get("Name")
            mtype = m.get("Type", "Runtime")
            if name:
                module_types[name] = mtype
                mods.append((name, mtype))
        plugins = {p.get("Name"): p.get("Enabled", False) for p in data.get("Plugins", [])}
        print(f"Project: {uprojects[0].name} | Engine: {data.get('EngineAssociation', '?')}")
        print(f"Modules: {mods}")
        print(f"DataValidation plugin enabled: {bool(plugins.get('DataValidation', False))}")

    for cs in sorted(source.rglob("*.Target.cs")):
        if is_skipped_path(cs.relative_to(source)):
            continue
        txt = cs.read_text(encoding="utf-8-sig", errors="replace")
        latest_bs = "BuildSettingsVersion.Latest" in txt
        latest_io = "EngineIncludeOrderVersion.Latest" in txt
        print(f"Target {cs.name}: LatestBuildSettings={latest_bs}, LatestIncludeOrder={latest_io}")

    for cs in sorted(source.rglob("*.Build.cs")):
        if is_skipped_path(cs.relative_to(source)):
            continue
        txt = cs.read_text(encoding="utf-8-sig", errors="replace")
        mod_name = cs.name[: -len(".Build.cs")]
        mod_type = module_types.get(mod_name, "Runtime")
        if mod_type in NON_RUNTIME_MODULE_TYPES:
            print(f"Module {cs.name} ({mod_type}): non-runtime module")
        else:
            has_editor_branch = "bBuildEditor" in txt
            print(f"Module {cs.name} ({mod_type}): runtime_has_bBuildEditor_branch={has_editor_branch}")

    cpp_files = [
        p
        for p in sorted(source.rglob("*"))
        if p.suffix.lower() in {".h", ".cpp", ".inl"}
        and p.is_file()
        and not is_skipped_path(p.relative_to(source))
    ]

    by_mod: dict[str, list[int]] = {}
    sizes: list[tuple[int, str]] = []
    no_pragma_once: list[str] = []
    unguarded_uobj_fields: list[str] = []
    runtime_checks: list[str] = []
    runtime_loadobject: list[str] = []
    hardcoded_game_paths: set[str] = set()
    load_hotspots: dict[str, list[str]] = {"json_file_load": [], "image_decode": [], "load_object_in_loop": []}
    log_temp_count = 0
    custom_log_cats = 0
    pragma_disables = 0
    b_bools = 0
    non_b_bools = 0
    long_line_files = 0
    max_line = (0, "")

    for p in cpp_files:
        rel_source = p.relative_to(source)
        rel = str(p.relative_to(root)).replace("\\", "/")
        text = p.read_text(encoding="utf-8-sig", errors="replace")
        lines = text.splitlines()
        mod = rel_source.parts[0]
        mod_type = module_types.get(mod, "Runtime")
        is_runtime_mod = mod_type not in NON_RUNTIME_MODULE_TYPES

        by_mod.setdefault(mod, [0, 0])
        by_mod[mod][0] += 1
        by_mod[mod][1] += len(lines)
        sizes.append((len(lines), rel))

        test_like = is_test_or_diag(rel_source)
        mx = max((len(line) for line in lines), default=0)
        if mx > 140:
            long_line_files += 1
        if mx > max_line[0]:
            max_line = (mx, rel)

        log_temp_count += len(re.findall(r"\bUE_LOG\s*\(\s*LogTemp\b", text))
        custom_log_cats += len(re.findall(r"\bDEFINE_LOG_CATEGORY\b|\bDECLARE_LOG_CATEGORY_EXTERN\b", text))
        pragma_disables += len(re.findall(r"#pragma\s+warning|CLANG_DIAGNOSTIC", text))

        if p.suffix.lower() == ".h":
            if "#pragma once" not in text:
                no_pragma_once.append(rel)
            if not test_like:
                for line in lines:
                    m = re.match(r"^\s*bool\s+([A-Za-z_]\w*)\s*(=|;|\{)", line)
                    if m:
                        nm = m.group(1)
                        if nm.startswith("b") and len(nm) > 1 and nm[1].isupper():
                            b_bools += 1
                        else:
                            non_b_bools += 1
            if "UCLASS(" in text:
                code_lines = strip_comments_preserving_lines(text)
                unguarded_uobj_fields.extend(scan_uclass_unguarded_pointers(lines, code_lines, rel))

        if is_runtime_mod and not test_like:
            for idx, line in enumerate(lines, 1):
                if re.search(r"\bcheck(f)?\s*\(", line):
                    runtime_checks.append(f"{rel}:{idx}: {line.strip()}")
                if re.search(r"\b(LoadObject|StaticLoadObject|LoadClass)\b", line):
                    runtime_loadobject.append(f"{rel}:{idx}")
            for m in re.finditer(r'TEXT\("(/Game/[^"]+)"\)', text):
                hardcoded_game_paths.add(m.group(1))
            for key, hits in scan_load_hotspots(text).items():
                load_hotspots[key].extend(f"{rel}:{n}" for n in hits)

    print("\n=== Module Footprint ===")
    for m, (cnt, loc) in sorted(by_mod.items()):
        print(f"  {m}: {cnt} files, {loc:,} lines")

    print("\n=== Convention Summary ===")
    print(f"  Headers missing #pragma once:                     {len(no_pragma_once)}")
    print(f"  Unguarded UObject*/AActor*/TObjectPtr in UCLASS:  {len(unguarded_uobj_fields)}")
    print(f"  UE_LOG(LogTemp, ...) calls:                       {log_temp_count} (custom log categories: {custom_log_cats})")
    print(f"  #pragma warning suppressions:                     {pragma_disables}")
    print(f"  Runtime check()/checkf() calls:                   {len(runtime_checks)}")
    print(f"  Runtime LoadObject/LoadClass calls:               {len(runtime_loadobject)}")
    print(f"  Runtime unique hardcoded /Game/ paths:            {len(hardcoded_game_paths)}")
    print(f"  Header bools (bPrefix / non-bPrefix):             {b_bools} / {non_b_bools}")
    print(f"  Files with lines >140 chars:                      {long_line_files} / {len(cpp_files)} (max {max_line[0]} in {max_line[1]})")

    print("\n=== Load-Time Hotspots (informational: measure before changing) ===")
    labels = {
        "json_file_load": "File load + JSON parse in runtime source",
        "image_decode": "Runtime FImageUtils image decode",
        "load_object_in_loop": "LoadObject/StaticLoadObject inside a loop",
    }
    for key, label in labels.items():
        print(f"  {label + ':':<50}{len(load_hotspots[key])}")
    for key, label in labels.items():
        for item in load_hotspots[key][:10]:
            print(f"    {key}: {item}")

    print("\n=== Largest 5 C++ Files ===")
    for loc, rel in sorted(sizes, reverse=True)[:5]:
        print(f"  {loc:6d}  {rel}")

    if no_pragma_once:
        print("\n=== Headers Missing #pragma once (up to 15) ===")
        for item in no_pragma_once[:15]:
            print(f"  {item}")

    if unguarded_uobj_fields:
        print("\n=== Unguarded UCLASS Object Pointer Fields (up to 15) ===")
        for item in unguarded_uobj_fields[:15]:
            print(f"  {item}")

    if check_format:
        cf = find_clang_format(clang_format_arg)
        has_cfg = (root / ".clang-format").exists()
        if not has_cfg:
            print("\nFormat check skipped: no .clang-format at project root.")
        elif not cf:
            print("\nFormat check failed: clang-format not found on PATH or user scripts.", file=sys.stderr)
            return 2
        else:
            targets = [p for p in cpp_files if p.suffix.lower() in {".h", ".cpp"}]
            diff_files: set[str] = set()
            for i in range(0, len(targets), 60):
                batch = [str(p.relative_to(root)) for p in targets[i : i + 60]]
                res = subprocess.run(
                    [cf, "--style=file", "--dry-run", *batch],
                    cwd=root,
                    capture_output=True,
                    text=True,
                    encoding="utf-8",
                    errors="replace",
                )
                if res.returncode != 0:
                    detail = (res.stderr or res.stdout or "").strip()
                    print(f"\nERROR: clang-format exited {res.returncode}:\n{detail}", file=sys.stderr)
                    return 2
                for line in res.stderr.splitlines():
                    m = re.match(r"^(.+\.(?:cpp|h)):(\d+):", line)
                    if m:
                        diff_files.add(m.group(1).replace("\\", "/"))
            print(f"\nclang-format drift: {len(diff_files)} / {len(targets)} files differ from .clang-format")

    return 1 if (unguarded_uobj_fields or no_pragma_once) else 0


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("project_root", nargs="?", default=".", help="Unreal project root directory")
    parser.add_argument("--check-format", action="store_true", help="Run clang-format --dry-run across Source/")
    parser.add_argument("--clang-format", help="Explicit path to clang-format executable")
    parser.add_argument("--fail-on-critical", action="store_true", help="Exit 1 if critical findings exist")
    args = parser.parse_args()
    status = audit(pathlib.Path(args.project_root), args.check_format, args.clang_format)
    if status == 2:
        return 2
    return status if args.fail_on_critical else 0


if __name__ == "__main__":
    sys.exit(main())
