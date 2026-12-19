#!/usr/bin/env python3
"""Find hexadecimal byte patterns in a file."""

from __future__ import annotations

import argparse
from pathlib import Path


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("file", type=Path)
    parser.add_argument("patterns", nargs="+")
    args = parser.parse_args()
    raw = args.file.read_bytes()
    for pattern in args.patterns:
        needle = bytes.fromhex(pattern.replace(" ", ""))
        offsets = []
        start = 0
        while True:
            offset = raw.find(needle, start)
            if offset < 0:
                break
            offsets.append(f"0x{offset:X}")
            start = offset + 1
        print(f"{pattern}: {', '.join(offsets) if offsets else 'not found'}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
