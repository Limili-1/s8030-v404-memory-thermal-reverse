#!/usr/bin/env python3
"""Hex/string inspection helper for firmware offsets."""

from __future__ import annotations

import argparse
import re
import uuid
from pathlib import Path


def hexdump(raw: bytes, start: int, length: int) -> str:
    chunk = raw[start : start + length]
    lines = []
    for row in range(0, len(chunk), 16):
        data = chunk[row : row + 16]
        hex_part = " ".join(f"{byte:02X}" for byte in data)
        ascii_part = "".join(chr(byte) if 32 <= byte <= 126 else "." for byte in data)
        lines.append(f"{start + row:08X}  {hex_part:<47}  {ascii_part}")
    return "\n".join(lines)


def nearby_strings(raw: bytes, center: int, radius: int, min_length: int) -> list[str]:
    start = max(0, center - radius)
    end = min(len(raw), center + radius)
    chunk = raw[start:end]
    output = []
    for match in re.finditer(rb"[\x20-\x7E]{" + str(min_length).encode() + rb",}", chunk):
        output.append(f"{start + match.start():08X} ascii {match.group().decode('ascii')}")
    unicode_pattern = rb"(?:[\x20-\x7E]\x00){" + str(min_length).encode() + rb",}"
    for match in re.finditer(unicode_pattern, chunk):
        text = match.group().decode("utf-16le", errors="replace")
        output.append(f"{start + match.start():08X} utf16 {text}")
    return output


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("file", type=Path)
    parser.add_argument("--offset", type=lambda value: int(value, 0), required=True)
    parser.add_argument("--length", type=lambda value: int(value, 0), default=0x100)
    parser.add_argument("--string-radius", type=lambda value: int(value, 0), default=0x400)
    parser.add_argument("--min-string", type=int, default=5)
    parser.add_argument("--guid", action="append", default=[])
    args = parser.parse_args()
    raw = args.file.read_bytes()
    for guid_text in args.guid:
        needle = uuid.UUID(guid_text).bytes_le
        offsets = []
        start = 0
        while True:
            offset = raw.find(needle, start)
            if offset < 0:
                break
            offsets.append(f"0x{offset:X}")
            start = offset + 1
        print(f"GUID {guid_text}: {', '.join(offsets) if offsets else 'not found'}")
    print(hexdump(raw, args.offset, args.length))
    print("\nNEARBY STRINGS")
    print("\n".join(nearby_strings(raw, args.offset, args.string_radius, args.min_string)))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
