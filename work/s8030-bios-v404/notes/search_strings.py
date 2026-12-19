#!/usr/bin/env python3
"""Search ASCII and UTF-16LE strings in a binary file."""

from __future__ import annotations

import argparse
from pathlib import Path


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("file", type=Path)
    parser.add_argument("terms", nargs="+")
    args = parser.parse_args()
    raw = args.file.read_bytes()
    for term in args.terms:
        print(f"TERM {term}")
        for encoding, needle in (
            ("ascii", term.encode("ascii", errors="ignore")),
            ("utf16le", term.encode("utf-16le")),
        ):
            if not needle:
                continue
            start = 0
            while True:
                offset = raw.find(needle, start)
                if offset < 0:
                    break
                print(f"  {encoding} 0x{offset:X}")
                start = offset + 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
