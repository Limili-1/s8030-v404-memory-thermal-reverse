#!/usr/bin/env python3
"""Extract AMD APCB images and locate known group headers."""

from __future__ import annotations

import argparse
import hashlib
import json
import struct
from pathlib import Path


APCB_SIGNATURE = b"APCB"
GROUP_MARKERS = [
    b"PSPG",
    b"MEMG",
    b"DFG",
    b"GNBG",
    b"FCHG",
    b"CPMG",
]


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("rom", type=Path)
    parser.add_argument("--out", type=Path, required=True)
    args = parser.parse_args()
    raw = args.rom.read_bytes()
    args.out.mkdir(parents=True, exist_ok=True)
    images = []
    search = 0
    while True:
        offset = raw.find(APCB_SIGNATURE, search)
        if offset < 0:
            break
        search = offset + 4
        if offset + 0x14 > len(raw):
            continue
        header_size, version = struct.unpack_from("<HH", raw, offset + 4)
        image_size, total_size, group_count = struct.unpack_from("<III", raw, offset + 8)
        if header_size != 0x80:
            continue
        if total_size < header_size or total_size > len(raw) - offset:
            continue
        payload = raw[offset : offset + total_size]
        path = args.out / f"apcb_{offset:08X}_v{version:04X}.bin"
        path.write_bytes(payload)
        markers = {}
        for marker in GROUP_MARKERS:
            locations = []
            start = 0
            while True:
                location = payload.find(marker, start)
                if location < 0:
                    break
                locations.append({
                    "offset": location,
                    "offset_hex": f"0x{location:X}",
                })
                start = location + 1
            if locations:
                markers[marker.decode("ascii")] = locations
        images.append({
            "rom_offset": offset,
            "rom_offset_hex": f"0x{offset:X}",
            "header_size": header_size,
            "version": version,
            "version_hex": f"0x{version:04X}",
            "image_size": image_size,
            "total_size": total_size,
            "group_count": group_count,
            "sha256": hashlib.sha256(payload).hexdigest(),
            "path": str(path.relative_to(args.out)),
            "group_markers": markers,
        })
    (args.out / "apcb_manifest.json").write_text(
        json.dumps({"images": images}, indent=2),
        encoding="utf-8",
    )
    print(json.dumps({"images": len(images)}, indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
