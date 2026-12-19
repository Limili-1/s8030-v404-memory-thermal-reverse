#!/usr/bin/env python3
"""Generate a SHA-256 manifest for the case handoff files."""

from __future__ import annotations

import argparse
import hashlib
import re
from pathlib import Path


CASE = Path(__file__).resolve().parents[1]
OUTPUT = CASE / "report" / "SHA256SUMS.txt"
ARTIFACT_FIELD = re.compile(r"^\s*-\s+artifact_path:\s*(\S.*?)\s*$", re.MULTILINE)


def sha256(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open("rb") as handle:
        for chunk in iter(lambda: handle.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()

    if args.check:
        failures = []
        checked = 0
        for line in OUTPUT.read_text(encoding="utf-8").splitlines():
            expected, relative = line.split("  ", 1)
            path = CASE / relative
            checked += 1
            if not path.is_file():
                failures.append(f"missing: {relative}")
            elif sha256(path) != expected:
                failures.append(f"mismatch: {relative}")
        if failures:
            print("\n".join(failures))
            return 1
        print(f"verified {checked} entries from {OUTPUT}")
        return 0

    files = {
        CASE / "scope.md",
        CASE / "timeline.md",
        CASE / "workitems.md",
    }
    files.update((CASE / "report").glob("*.md"))
    files.update((CASE / "report").glob("*.mmd"))
    files.update((CASE / "evidence").glob("E-*.md"))

    for evidence in (CASE / "evidence").glob("E-*.md"):
        text = evidence.read_text(encoding="utf-8-sig")
        for value in ARTIFACT_FIELD.findall(text):
            if value.lower() != "n/a":
                files.add(CASE / value.replace("\\", "/"))

    paths = sorted(
        (path for path in files if path.is_file() and path.resolve() != OUTPUT.resolve()),
        key=lambda path: path.relative_to(CASE).as_posix(),
    )
    lines = [
        f"{sha256(path)}  {path.relative_to(CASE).as_posix()}"
        for path in paths
    ]
    OUTPUT.write_text("\n".join(lines) + "\n", encoding="utf-8")
    print(f"wrote {len(lines)} entries to {OUTPUT}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
