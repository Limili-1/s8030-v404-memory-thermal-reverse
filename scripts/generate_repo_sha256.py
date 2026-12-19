#!/usr/bin/env python3
"""Generate SHA256SUMS.txt for the repository content."""

from __future__ import annotations

import argparse
import hashlib
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
OUTPUT = ROOT / "SHA256SUMS.txt"
EXCLUDED_PARTS = {".git", "__pycache__"}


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
            path = ROOT / relative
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

    files = sorted(
        (
            path
            for path in ROOT.rglob("*")
            if path.is_file()
            and path.resolve() != OUTPUT.resolve()
            and not EXCLUDED_PARTS.intersection(path.relative_to(ROOT).parts)
        ),
        key=lambda path: path.relative_to(ROOT).as_posix(),
    )
    lines = [
        f"{sha256(path)}  {path.relative_to(ROOT).as_posix()}"
        for path in files
    ]
    OUTPUT.write_text("\n".join(lines) + "\n", encoding="utf-8")
    print(f"wrote {len(lines)} entries to {OUTPUT}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
