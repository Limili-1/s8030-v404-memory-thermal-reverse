#!/usr/bin/env python3
"""Extract AMD PSP directory entries from the BIOS image."""

from __future__ import annotations

import argparse
import hashlib
import json
import struct
from pathlib import Path


PSP_SIGNATURE = b"$PSP"


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("rom", type=Path)
    parser.add_argument("--out", type=Path, required=True)
    args = parser.parse_args()
    raw = args.rom.read_bytes()
    args.out.mkdir(parents=True, exist_ok=True)
    directories = []
    search = 0
    while True:
        start = raw.find(PSP_SIGNATURE, search)
        if start < 0:
            break
        search = start + 4
        if start + 16 > len(raw):
            continue
        checksum = struct.unpack_from("<I", raw, start + 4)[0]
        total_entries = struct.unpack_from("<I", raw, start + 8)[0]
        additional_info = struct.unpack_from("<I", raw, start + 12)[0]
        if total_entries == 0 or total_entries > 128:
            continue
        entries = []
        valid = True
        for index in range(total_entries):
            entry_offset = start + 16 + index * 16
            if entry_offset + 16 > len(raw):
                valid = False
                break
            entry_type, size, address = struct.unpack_from("<IIQ", raw, entry_offset)
            if entry_type == 0xFFFFFFFF:
                continue
            if size == 0 or address >= len(raw) or size > len(raw) - address:
                continue
            payload = raw[address : address + size]
            path = args.out / f"psp_{start:08X}_type_{entry_type:02X}_{address:08X}.bin"
            path.write_bytes(payload)
            entries.append({
                "index": index,
                "type": entry_type,
                "size": size,
                "address": address,
                "address_hex": f"0x{address:X}",
                "sha256": hashlib.sha256(payload).hexdigest(),
                "path": str(path.relative_to(args.out)),
                "head_hex": payload[:32].hex(),
            })
        if valid:
            directories.append({
                "offset": start,
                "offset_hex": f"0x{start:X}",
                "checksum": checksum,
                "total_entries": total_entries,
                "additional_info": additional_info,
                "entries": entries,
            })
    (args.out / "psp_manifest.json").write_text(
        json.dumps({"directories": directories}, indent=2),
        encoding="utf-8",
    )
    print(json.dumps({
        "directories": len(directories),
        "entries": sum(len(entry["entries"]) for entry in directories),
    }, indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
