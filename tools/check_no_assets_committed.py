"""Verify that no proprietary third-party assets are committed to git.

When local reference fixtures are linked via `tests/golden`, this script verifies:
1. `tests/golden` (if present) is a symlink rather than a real committed directory;
2. no tracked file uses a disallowed asset extension outside the explicit open-licensed allowlist;
3. the optional `P3D_GOLDEN` fixture directory is not inside the repository tree.

Usage: python3 tools/check_no_assets_committed.py [root]
"""

import os
import subprocess
import sys
from pathlib import Path

DISALLOWED_EXTENSIONS = {
    ".dxt", ".dds", ".paint", ".glb", ".gltf", ".3mf", ".fbx",
    ".obj", ".stl", ".ply", ".png", ".jpg", ".jpeg", ".mp4", ".ttf",
    ".xbf", ".pri", ".p7x", ".dll", ".exe", ".winmd",
}
REFERENCE_DIR = os.environ.get("P3D_GOLDEN", str(Path.home() / "golden"))
SUBMODULES = (".", "analysis")


def tracked_files(root, submodule):
    base = root / submodule if submodule != "." else root
    if not (base / ".git").exists():
        return None
    r = subprocess.run(["git", "-C", str(base), "ls-files"],
                       capture_output=True, text=True)
    if r.returncode != 0:
        return None
    return [line for line in r.stdout.splitlines() if line.strip()]


def main(root_arg):
    root = Path(root_arg).resolve()
    failures = 0

    link = root / "tests" / "golden"
    if link.is_symlink():
        target = Path(link.readlink())
        print("tests/golden: symlink to %s" % target)
        if not target.exists():
            print("   FAIL: symlink target does not exist")
            failures += 1
    elif link.exists():
        print("tests/golden: real directory instead of symlink")
        print("   FAIL: replace with a symlink outside the repository")
        failures += 1
    else:
        print("tests/golden: not present (OK for public checkouts)")

    ref = Path(REFERENCE_DIR).expanduser().resolve()
    inside = ref == root or ref in root.parents
    print("reference directory inside repository: %s" % ("yes" if inside else "no"))
    if inside:
        failures += 1

    has_open_asset_license = (root / "src/app/assets/LICENSE").is_file()

    allowed_exceptions = {
        "src/app/assets/Phosphor.ttf",
        "src/app/assets/GoldenPaint.png",
        "tools/packaging/linux/io.github.golden_paint.GoldenPaint.png",
        *(f"tools/packaging/linux/icons/{s}x{s}/io.github.golden_paint.GoldenPaint.png"
          for s in (16, 24, 32, 48, 64, 128, 256)),
        "docs/screenshots/light_en.png",
        "docs/screenshots/dark_en.png",
    }

    total = 0
    for sub in SUBMODULES:
        files = tracked_files(root, sub)
        if files is None:
            print("%s: no git repository, skipping" % sub)
            continue
        bad = [
            f for f in files
            if Path(f).suffix.lower() in DISALLOWED_EXTENSIONS
            and not (sub == "." and f in allowed_exceptions and has_open_asset_license)
        ]
        total += len(bad)
        print("%s: %d tracked files, %d disallowed asset(s)"
              % (sub, len(files), len(bad)))
        for f in bad[:10]:
            print("   FAIL: %s" % f)
    if total:
        failures += 1

    print("----")
    print("disallowed committed assets: %d" % total)
    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1] if len(sys.argv) > 1 else "."))
