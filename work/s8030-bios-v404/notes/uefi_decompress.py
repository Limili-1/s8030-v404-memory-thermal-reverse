#!/usr/bin/env python3
"""Decompress UEFI LZMA guided sections and extract nested modules."""

from __future__ import annotations

import csv
import json
import lzma
import sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import uefi_extract as ue


LZMA_GUIDS = {
    "ee4e5898-3914-4259-9d6e-dc7bd79403cf",
    "d42ae6bd-1352-4bfb-909a-ca72a6eae889",
}


def read_jsonl(path: Path) -> list[dict[str, object]]:
    with path.open(encoding="utf-8") as source:
        return [json.loads(line) for line in source if line.strip()]


def try_decompress(raw: bytes) -> tuple[bytes | None, str]:
    attempts: list[tuple[str, int, list[int] | None]] = [
        ("auto", lzma.FORMAT_AUTO, None),
        ("alone", lzma.FORMAT_ALONE, None),
    ]
    if len(raw) >= 5:
        props = raw[0]
        if props < 9 * 5 * 5:
            lc = props % 9
            remainder = props // 9
            lp = remainder % 5
            pb = remainder // 5
            dict_size = 1 << 24
            if len(raw) >= 9:
                dict_size = int.from_bytes(raw[5:9], "little")
            if 4096 <= dict_size <= (1 << 30):
                filters = [{
                    "id": lzma.FILTER_LZMA1,
                    "dict_size": dict_size,
                    "lc": lc,
                    "lp": lp,
                    "pb": pb,
                }]
                attempts.append(("raw_lzma1", lzma.FORMAT_RAW, filters))
    errors: list[str] = []
    for name, fmt, filters in attempts:
        try:
            kwargs = {}
            if filters is not None:
                kwargs["filters"] = filters
            output = lzma.decompress(raw, format=fmt, **kwargs)
            if output:
                return output, name
        except Exception as exc:
            errors.append(f"{name}:{exc}")
    return None, " | ".join(errors)


def collect_image_sections(sections: list[ue.Section]) -> list[ue.Section]:
    output: list[ue.Section] = []
    for section in ue.find_nested_sections(sections):
        if section.section_type in (0x10, 0x11, 0x12):
            output.append(section)
    return output


def main() -> int:
    if len(sys.argv) != 3:
        print("usage: uefi_decompress.py <uefi_extract_dir> <rom_path>")
        return 2
    extract_dir = Path(sys.argv[1]).resolve()
    rom_path = Path(sys.argv[2]).resolve()
    rom = rom_path.read_bytes()
    sections = read_jsonl(extract_dir / "sections.jsonl")
    out_dir = extract_dir / "decompressed"
    module_dir = out_dir / "modules"
    fv_dir = out_dir / "volumes"
    out_dir.mkdir(exist_ok=True)
    module_dir.mkdir(exist_ok=True)
    fv_dir.mkdir(exist_ok=True)

    rows: list[dict[str, object]] = []
    module_count = 0
    volume_count = 0
    for section in sections:
        if section.get("section_type") != 2:
            continue
        extra = section.get("extra") or {}
        if extra.get("section_definition_guid") not in LZMA_GUIDS:
            continue
        section_offset = int(section["offset"])
        section_size = int(section["size"])
        data_offset = int(extra.get("data_offset") or 24)
        # EFI_GUID_DEFINED_SECTION.DataOffset is measured from the start of the
        # section header, not from the encapsulating GUID header.
        compressed_offset = section_offset + data_offset
        compressed_size = section_size - data_offset
        compressed = rom[compressed_offset : compressed_offset + compressed_size]
        decompressed, method = try_decompress(compressed)
        row: dict[str, object] = {
            "file_guid": section.get("file_guid"),
            "file_ui_name": section.get("file_ui_name"),
            "file_offset": section.get("file_offset"),
            "file_offset_hex": section.get("file_offset_hex"),
            "section_offset": section.get("section_offset"),
            "section_offset_hex": section.get("section_offset_hex"),
            "compressed_offset": compressed_offset,
            "compressed_offset_hex": f"0x{compressed_offset:X}",
            "compressed_size": compressed_size,
            "decompressed_size": 0,
            "method": method,
            "status": "failed",
            "blob_path": "",
            "nested_fv_count": 0,
            "nested_image_count": 0,
        }
        row.update({
            "section_offset": section.get("offset"),
            "section_offset_hex": section.get("offset_hex"),
        })
        if decompressed is None:
            rows.append(row)
            continue
        stem = f"{int(section['offset']):08X}_{ue.safe_name(str(section.get('file_ui_name') or ''), 'section')}"
        blob_path = out_dir / f"{stem}.bin"
        blob_path.write_bytes(decompressed)
        row["status"] = "ok"
        row["decompressed_size"] = len(decompressed)
        row["blob_path"] = str(blob_path.relative_to(extract_dir))

        nested_volumes = ue.discover_volumes(decompressed)
        for volume in nested_volumes:
            ue.parse_volume(decompressed, volume)
            fv_path = fv_dir / f"{stem}_fv{volume.index:02d}_{volume.offset:08X}.bin"
            fv_path.write_bytes(decompressed[volume.offset : volume.offset + volume.length])
            volume_count += 1
            for ffs in volume.files:
                for image_section in collect_image_sections(ffs.sections):
                    raw = decompressed[
                        image_section.payload_offset :
                        image_section.payload_offset + image_section.payload_size
                    ]
                    if raw[:2] not in (b"MZ", b"VZ"):
                        continue
                    module_stem = ue.safe_name(
                        f"d{stem}_{ffs.offset:08X}_{ffs.file_type_name}_{ffs.guid}_{ffs.ui_name}",
                        "uefi_module",
                    )
                    module_path = module_dir / f"{module_stem}.efi"
                    module_path.write_bytes(raw)
                    module_count += 1
        row["nested_fv_count"] = len(nested_volumes)

        # Some UEFI compressors emit a section stream instead of a complete FV.
        parsed_sections = ue.parse_sections(
            decompressed,
            0,
            len(decompressed),
            str(section.get("file_guid") or ""),
            0,
        )
        for image_section in collect_image_sections(parsed_sections):
            raw = decompressed[
                image_section.payload_offset :
                image_section.payload_offset + image_section.payload_size
            ]
            if raw[:2] not in (b"MZ", b"VZ"):
                continue
            module_stem = ue.safe_name(
                f"section_{int(section['offset']):08X}_{image_section.offset:08X}_{image_section.section_type_name}",
                "uefi_module",
            )
            module_path = module_dir / f"{module_stem}.efi"
            module_path.write_bytes(raw)
            module_count += 1
        row["nested_image_count"] = module_count
        rows.append(row)

    if rows:
        with (out_dir / "decompressed_sections.csv").open("w", newline="", encoding="utf-8") as out:
            writer = csv.DictWriter(out, fieldnames=list(rows[0].keys()))
            writer.writeheader()
            writer.writerows(rows)
    summary = {
        "lzma_sections": len(rows),
        "decompressed": sum(1 for row in rows if row["status"] == "ok"),
        "failed": sum(1 for row in rows if row["status"] != "ok"),
        "nested_volumes": volume_count,
        "nested_modules": module_count,
        "methods": Counter(str(row["method"]) if row["status"] == "ok" else "failed" for row in rows),
    }
    (out_dir / "summary.json").write_text(
        json.dumps(summary, indent=2, ensure_ascii=False),
        encoding="utf-8",
    )
    print(json.dumps(summary, indent=2, ensure_ascii=False))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
