#!/usr/bin/env python3
"""Extract implicit-ID SCSU strings from the AMD memory status HII block."""

from __future__ import annotations

import argparse
import json
from pathlib import Path


def read_utf16z(raw: bytes, offset: int) -> tuple[str, int]:
    end = offset
    while end + 1 < len(raw):
        if raw[end] == 0 and raw[end + 1] == 0:
            break
        end += 2
    text = raw[offset:end].decode("utf-16le", errors="replace")
    return text, end + 2


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("file", type=Path)
    parser.add_argument("--start", type=lambda value: int(value, 0), required=True)
    parser.add_argument("--end", type=lambda value: int(value, 0), required=True)
    parser.add_argument("--out", type=Path)
    args = parser.parse_args()
    raw = args.file.read_bytes()
    cursor = args.start
    string_id = 1
    rows = []
    while cursor < args.end:
        block_type = raw[cursor]
        if block_type == 0:
            break
        if block_type == 0x14:
            text, next_cursor = read_utf16z(raw, cursor + 1)
            rows.append({
                "string_id": string_id,
                "offset": cursor,
                "offset_hex": f"0x{cursor:X}",
                "block_type": block_type,
                "text": text,
            })
            string_id += 1
            cursor = next_cursor
            continue
        break
    output = json.dumps(rows, indent=2, ensure_ascii=False)
    if args.out:
        args.out.write_text(output, encoding="utf-8")
        print(f"WROTE {args.out} ({len(rows)} strings)")
    else:
        print(output)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
