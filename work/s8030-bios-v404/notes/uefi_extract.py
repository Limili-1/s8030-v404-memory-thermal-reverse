#!/usr/bin/env python3
"""Read-only UEFI firmware parser for the S8030GM2NE V4.04 image."""

from __future__ import annotations

import argparse
import csv
import json
import re
import struct
import uuid
from dataclasses import dataclass, field
from pathlib import Path
from typing import Iterable


FV_SIGNATURE = b"_FVH"
FFS_HEADER_SIZE = 24
FFS_HEADER2_SIZE = 32
FFS_ATTRIB_LARGE_FILE = 0x01

FILE_TYPES = {
    0x00: "FREE_SPACE",
    0x01: "RAW",
    0x02: "DS",
    0x03: "SECURITY_CORE",
    0x04: "PEI_CORE",
    0x05: "DXE_CORE",
    0x06: "PEIM",
    0x07: "DRIVER",
    0x08: "COMBINED_PEIM_DRIVER",
    0x09: "APPLICATION",
    0x0A: "SMM",
    0x0B: "FIRMWARE_VOLUME_IMAGE",
    0x0C: "COMBINED_SMM_DXE",
    0x0D: "SMM_CORE",
    0x0E: "MM_STANDALONE",
    0x0F: "MM_CORE_STANDALONE",
    0xF0: "PADDING",
    0xF1: "DXE_DEPEX",
}

SECTION_TYPES = {
    0x00: "END",
    0x01: "COMPRESSION",
    0x02: "GUID_DEFINED",
    0x03: "DISPOSABLE",
    0x10: "PE32",
    0x11: "PIC",
    0x12: "TE",
    0x13: "DXE_DEPEX",
    0x14: "VERSION",
    0x15: "UI",
    0x16: "COMPATIBILITY16",
    0x17: "FV_IMAGE",
    0x18: "FREE_FORM_SUBTYPE_GUID",
    0x19: "RAW",
    0x1A: "PEI_DEPEX",
    0x1B: "SMM_DEPEX",
}

KNOWN_GUIDS = {
    "8c8ce578-8a3d-4f1c-9935-896185c32dd3": "FFS_FILE_SYSTEM",
    "5473c07a-3dcb-4dca-bd6f-1e9689e7349a": "FFS_FILE_SYSTEM2",
    "ee4e5898-3914-4259-9d6e-dc7bd79403cf": "LZMA_COMPRESSION",
    "d42ae6bd-1352-4bfb-909a-ca72a6eae889": "LZMA_COMPRESSION_ALTERNATE",
    "fc1bcdb0-7d31-49aa-936a-a4600d9dd083": "CRC32_GUIDED_SECTION",
    "1d58c920-ac9f-4ea9-b40a-4c7a07f4c9ab": "UEFI_BOOT_LOGO",
}

MEMORY_KEYWORDS = [
    "DDR4",
    "DDR",
    "DRAM",
    "DIMM",
    "memory",
    "mem",
    "UMC",
    "TSOD",
    "temperature",
    "thermal",
    "throttle",
    "critical",
    "trip",
    "train",
    "training",
    "interleave",
    "NPS",
    "NUMA",
    "fabric",
    "UMC",
    "DF",
    "SMU",
    "HSMP",
    "APBDIS",
    "Pstate",
    "P-state",
    "Fmax",
    "Boost",
    "EfficiencyMode",
    "HTC",
    "Tctl",
    "Tccd",
    "bandwidth",
    "frequency",
    "clock",
    "speed",
    "3200",
    "2933",
    "2666",
    "2400",
    "AGESA",
    "Milan",
    "Rome",
    "APCB",
    "PMU",
    "MPIO",
    "CBS",
]


@dataclass
class FirmwareVolume:
    index: int
    offset: int
    length: int
    header_length: int
    guid: str
    files: list["FfsFile"] = field(default_factory=list)


@dataclass
class FfsFile:
    fv_index: int
    offset: int
    size: int
    file_type: int
    file_type_name: str
    attributes: int
    state: int
    guid: str
    ui_name: str = ""
    sections: list["Section"] = field(default_factory=list)
    path: str = ""


@dataclass
class Section:
    file_guid: str
    offset: int
    size: int
    section_type: int
    section_type_name: str
    header_size: int
    payload_offset: int
    payload_size: int
    children: list["Section"] = field(default_factory=list)
    extra: dict[str, object] = field(default_factory=dict)


def guid_from_le_bytes(raw: bytes) -> str:
    if len(raw) != 16:
        return raw.hex()
    return str(uuid.UUID(bytes_le=raw))


def u24(raw: bytes) -> int:
    return raw[0] | (raw[1] << 8) | (raw[2] << 16)


def align(value: int, boundary: int = 8) -> int:
    return (value + boundary - 1) & ~(boundary - 1)


def decode_ui(payload: bytes) -> str:
    if not payload:
        return ""
    try:
        text = payload.decode("utf-16le", errors="ignore")
    except Exception:
        return ""
    text = text.replace("\x00", "").strip()
    text = re.sub(r"\s+", " ", text)
    return text[:200]


def parse_sections(
    data: bytes,
    start: int,
    end: int,
    file_guid: str,
    rom_offset_base: int,
) -> list[Section]:
    sections: list[Section] = []
    cursor = start
    while cursor + 4 <= end:
        size24 = u24(data[cursor : cursor + 3])
        section_type = data[cursor + 3]
        header_size = 4
        section_size = size24
        if size24 == 0xFFFFFF:
            if cursor + 8 > end:
                break
            section_size = struct.unpack_from("<I", data, cursor + 4)[0]
            header_size = 8
        if section_size == 0 or cursor + section_size > end:
            break
        if section_type == 0 and section_size <= 4:
            break
        payload_offset = cursor + header_size
        payload_size = section_size - header_size
        section = Section(
            file_guid=file_guid,
            offset=rom_offset_base + cursor,
            size=section_size,
            section_type=section_type,
            section_type_name=SECTION_TYPES.get(section_type, f"UNKNOWN_0x{section_type:02X}"),
            header_size=header_size,
            payload_offset=rom_offset_base + payload_offset,
            payload_size=payload_size,
        )
        payload = data[payload_offset : payload_offset + payload_size]

        if section_type == 0x15:
            section.extra["ui_name"] = decode_ui(payload)
        elif section_type in (0x10, 0x11, 0x12):
            magic = payload[:4]
            section.extra["image_magic"] = magic.hex()
        elif section_type == 0x01 and len(payload) >= 5:
            uncompressed_size = struct.unpack_from("<I", payload, 0)[0]
            compression_type = payload[4]
            section.extra["uncompressed_size"] = uncompressed_size
            section.extra["compression_type"] = compression_type
        elif section_type == 0x02 and len(payload) >= 20:
            section.extra["section_definition_guid"] = guid_from_le_bytes(payload[:16])
            section.extra["data_offset"] = struct.unpack_from("<H", payload, 16)[0]
            section.extra["attributes"] = struct.unpack_from("<H", payload, 18)[0]
        elif section_type == 0x17:
            # Nested FV sections are parsed by the top-level FV scanner.
            section.extra["nested_fv_hint"] = FV_SIGNATURE in payload[:0x100]
        elif section_type in (0x03, 0x18, 0x19):
            child_start = 0
        else:
            child_start = -1

        # DISPOSABLE, FREE_FORM_SUBTYPE_GUID and RAW may contain nested sections.
        if section_type == 0x03 and payload_size >= 4:
            possible = payload[3]
            if possible in SECTION_TYPES and possible != 0:
                section.children = parse_sections(
                    data,
                    payload_offset,
                    payload_offset + payload_size,
                    file_guid,
                    rom_offset_base,
                )
        elif section_type == 0x18 and payload_size > 20:
            child_offset = 20
            if child_offset + 4 <= payload_size and payload[child_offset + 3] in SECTION_TYPES:
                section.children = parse_sections(
                    data,
                    payload_offset + child_offset,
                    payload_offset + payload_size,
                    file_guid,
                    rom_offset_base,
                )

        sections.append(section)
        cursor += align(section_size, 4)
    return sections


def find_nested_sections(sections: Iterable[Section]) -> Iterable[Section]:
    for section in sections:
        yield section
        yield from find_nested_sections(section.children)


def file_ui_name(file_obj: FfsFile) -> str:
    for section in find_nested_sections(file_obj.sections):
        name = section.extra.get("ui_name")
        if isinstance(name, str) and name.strip():
            return name.strip()
    return ""


def parse_ffs_file(data: bytes, pos: int, end: int, fv_index: int) -> FfsFile | None:
    if pos + FFS_HEADER_SIZE > end:
        return None
    guid = guid_from_le_bytes(data[pos : pos + 16])
    integrity = struct.unpack_from("<H", data, pos + 16)[0]
    file_type = data[pos + 18]
    attributes = data[pos + 19]
    size = u24(data[pos + 20 : pos + 23])
    state = data[pos + 23]
    header_size = FFS_HEADER_SIZE
    if attributes & FFS_ATTRIB_LARGE_FILE:
        if pos + FFS_HEADER2_SIZE > end or size != 0xFFFFFF:
            return None
        size = struct.unpack_from("<Q", data, pos + 24)[0]
        header_size = FFS_HEADER2_SIZE
    if size < header_size or pos + size > end:
        return None
    if state & 0x01 or (state & 0x04):
        return None
    file_type_name = FILE_TYPES.get(file_type, f"UNKNOWN_0x{file_type:02X}")
    if file_type_name in {"FREE_SPACE", "PADDING"}:
        return FfsFile(
            fv_index=fv_index,
            offset=pos,
            size=size,
            file_type=file_type,
            file_type_name=file_type_name,
            attributes=attributes,
            state=state,
            guid=guid,
        )
    sections = parse_sections(data, pos + header_size, pos + size, guid, 0)
    result = FfsFile(
        fv_index=fv_index,
        offset=pos,
        size=size,
        file_type=file_type,
        file_type_name=file_type_name,
        attributes=attributes,
        state=state,
        guid=guid,
        sections=sections,
    )
    result.ui_name = file_ui_name(result)
    return result


def discover_volumes(data: bytes) -> list[FirmwareVolume]:
    candidates: list[FirmwareVolume] = []
    seen: set[tuple[int, int]] = set()
    for match in re.finditer(re.escape(FV_SIGNATURE), data):
        sig_offset = match.start()
        header_offset = sig_offset - 0x28
        if header_offset < 0:
            continue
        if header_offset + 0x38 > len(data):
            continue
        guid = guid_from_le_bytes(data[header_offset : header_offset + 16])
        fv_length = struct.unpack_from("<Q", data, header_offset + 0x20)[0]
        attributes = struct.unpack_from("<I", data, header_offset + 0x2C)[0]
        header_length = struct.unpack_from("<H", data, header_offset + 0x30)[0]
        ext_header_offset = struct.unpack_from("<H", data, header_offset + 0x34)[0]
        if not (0x38 <= header_length <= 0x1000):
            continue
        if fv_length < header_length or fv_length > len(data) - header_offset:
            continue
        if fv_length > 0x20000000:
            continue
        actual_header = ext_header_offset or header_length
        if actual_header < header_length or actual_header >= fv_length:
            continue
        key = (header_offset, fv_length)
        if key in seen:
            continue
        seen.add(key)
        candidates.append(
            FirmwareVolume(
                index=len(candidates),
                offset=header_offset,
                length=fv_length,
                header_length=actual_header,
                guid=guid,
            )
        )
    # Remove duplicate nested hits where a larger volume already covers the smaller.
    result: list[FirmwareVolume] = []
    for cand in sorted(candidates, key=lambda x: (-x.length, x.offset)):
        if any(
            parent.offset <= cand.offset
            and cand.offset + cand.length <= parent.offset + parent.length
            for parent in result
        ):
            continue
        result.append(cand)
    result.sort(key=lambda x: x.offset)
    for idx, fv in enumerate(result):
        fv.index = idx
    return result


def parse_volume(data: bytes, fv: FirmwareVolume) -> None:
    cursor = align(fv.offset + fv.header_length, 8)
    end = fv.offset + fv.length
    safety = 0
    while cursor + FFS_HEADER_SIZE <= end and safety < 100000:
        safety += 1
        ffs = parse_ffs_file(data, cursor, end, fv.index)
        if ffs is None:
            cursor += 8
            continue
        fv.files.append(ffs)
        cursor = align(cursor + ffs.size, 8)


def ascii_strings(raw: bytes, min_len: int) -> Iterable[tuple[int, str, str]]:
    for m in re.finditer(rb"[\x20-\x7E]{" + str(min_len).encode() + rb",}", raw):
        yield m.start(), "ascii", m.group().decode("ascii", errors="replace")


def unicode_strings(raw: bytes, min_len: int) -> Iterable[tuple[int, str, str]]:
    pattern = re.compile(rb"(?:[\x20-\x7E]\x00){" + str(min_len).encode() + rb",}")
    for m in pattern.finditer(raw):
        yield m.start(), "utf16le", m.group().decode("utf-16le", errors="replace")


def extract_strings(raw: bytes, min_len: int) -> list[tuple[int, str, str]]:
    result = list(ascii_strings(raw, min_len))
    result.extend(unicode_strings(raw, min_len))
    result.sort(key=lambda x: x[0])
    return result


def safe_name(text: str, fallback: str) -> str:
    text = re.sub(r"[^A-Za-z0-9._-]+", "_", text).strip("._")
    return (text or fallback)[:96]


def section_to_dict(section: Section) -> dict[str, object]:
    return {
        "file_guid": section.file_guid,
        "offset": section.offset,
        "offset_hex": f"0x{section.offset:X}",
        "size": section.size,
        "section_type": section.section_type,
        "section_type_name": section.section_type_name,
        "header_size": section.header_size,
        "payload_offset": section.payload_offset,
        "payload_offset_hex": f"0x{section.payload_offset:X}",
        "payload_size": section.payload_size,
        "extra": section.extra,
        "children": [section_to_dict(child) for child in section.children],
    }


def write_outputs(rom_path: Path, out_dir: Path, min_len: int) -> dict[str, object]:
    data = rom_path.read_bytes()
    out_dir.mkdir(parents=True, exist_ok=True)
    module_dir = out_dir / "modules"
    module_dir.mkdir(exist_ok=True)

    volumes = discover_volumes(data)
    for volume in volumes:
        parse_volume(data, volume)

    manifest: dict[str, object] = {
        "rom": str(rom_path),
        "rom_size": len(data),
        "volume_count": len(volumes),
        "ffs_file_count": sum(len(volume.files) for volume in volumes),
        "volumes": [],
    }
    sections_flat: list[dict[str, object]] = []
    module_rows: list[dict[str, object]] = []

    for volume in volumes:
        volume_obj: dict[str, object] = {
            "index": volume.index,
            "offset": volume.offset,
            "offset_hex": f"0x{volume.offset:X}",
            "length": volume.length,
            "length_hex": f"0x{volume.length:X}",
            "header_length": volume.header_length,
            "guid": volume.guid,
            "guid_name": KNOWN_GUIDS.get(volume.guid, ""),
            "files": [],
        }
        for ffs in volume.files:
            file_obj: dict[str, object] = {
                "offset": ffs.offset,
                "offset_hex": f"0x{ffs.offset:X}",
                "size": ffs.size,
                "type": ffs.file_type,
                "type_name": ffs.file_type_name,
                "attributes": ffs.attributes,
                "state": ffs.state,
                "guid": ffs.guid,
                "ui_name": ffs.ui_name,
                "sections": [section_to_dict(section) for section in ffs.sections],
            }
            volume_obj["files"].append(file_obj)
            for section in find_nested_sections(ffs.sections):
                sections_flat.append(
                    {
                        "fv_index": volume.index,
                        "file_offset": ffs.offset,
                        "file_offset_hex": f"0x{ffs.offset:X}",
                        "file_guid": ffs.guid,
                        "file_ui_name": ffs.ui_name,
                        "file_type": ffs.file_type_name,
                        **section_to_dict(section),
                    }
                )
                if section.section_type in (0x10, 0x11, 0x12):
                    raw = data[section.payload_offset : section.payload_offset + section.payload_size]
                    magic = raw[:2]
                    if magic not in (b"MZ", b"VZ"):
                        continue
                    stem = safe_name(
                        f"{volume.index:02d}_{ffs.offset:08X}_{ffs.file_type_name}_"
                        f"{ffs.guid}_{ffs.ui_name}",
                        "uefi_module",
                    )
                    ext = ".efi"
                    module_path = module_dir / f"{stem}{ext}"
                    module_path.write_bytes(raw)
                    module_rows.append(
                        {
                            "module_path": str(module_path),
                            "relative_path": str(module_path.relative_to(out_dir)),
                            "fv_index": volume.index,
                            "file_offset": ffs.offset,
                            "file_offset_hex": f"0x{ffs.offset:X}",
                            "file_guid": ffs.guid,
                            "file_ui_name": ffs.ui_name,
                            "file_type": ffs.file_type_name,
                            "section_type": section.section_type_name,
                            "section_offset": section.offset,
                            "section_offset_hex": f"0x{section.offset:X}",
                            "section_size": section.size,
                            "magic": magic.decode("ascii", errors="replace"),
                        }
                    )
        manifest["volumes"].append(volume_obj)

    manifest["module_count"] = len(module_rows)
    (out_dir / "manifest.json").write_text(
        json.dumps(manifest, indent=2, ensure_ascii=False), encoding="utf-8"
    )
    with (out_dir / "sections.jsonl").open("w", encoding="utf-8") as out:
        for row in sections_flat:
            out.write(json.dumps(row, ensure_ascii=False) + "\n")
    with (out_dir / "modules.csv").open("w", newline="", encoding="utf-8") as out:
        writer = csv.DictWriter(out, fieldnames=list(module_rows[0].keys()) if module_rows else ["module_path"])
        writer.writeheader()
        writer.writerows(module_rows)

    keyword_lower = [keyword.lower() for keyword in MEMORY_KEYWORDS]
    string_rows: list[dict[str, object]] = []
    keyword_rows: list[dict[str, object]] = []
    for source in [rom_path] + [Path(row["module_path"]) for row in module_rows]:
        raw = source.read_bytes()
        source_name = source.name
        for offset, encoding, text in extract_strings(raw, min_len):
            lower = text.lower()
            hits = [keyword for keyword in MEMORY_KEYWORDS if keyword.lower() in lower]
            if hits:
                row = {
                    "source": source_name,
                    "offset": offset,
                    "offset_hex": f"0x{offset:X}",
                    "encoding": encoding,
                    "keywords": ",".join(hits),
                    "text": text,
                }
                keyword_rows.append(row)
            if source != rom_path:
                string_rows.append(
                    {
                        "source": source_name,
                        "offset": offset,
                        "offset_hex": f"0x{offset:X}",
                        "encoding": encoding,
                        "text": text,
                    }
                )

    with (out_dir / "module_strings.tsv").open("w", newline="", encoding="utf-8") as out:
        writer = csv.DictWriter(out, delimiter="\t", fieldnames=["source", "offset", "offset_hex", "encoding", "text"])
        writer.writeheader()
        writer.writerows(string_rows)
    with (out_dir / "memory_keyword_strings.tsv").open("w", newline="", encoding="utf-8") as out:
        writer = csv.DictWriter(
            out,
            delimiter="\t",
            fieldnames=["source", "offset", "offset_hex", "encoding", "keywords", "text"],
        )
        writer.writeheader()
        writer.writerows(keyword_rows)

    manifest["keyword_string_count"] = len(keyword_rows)
    manifest["module_string_count"] = len(string_rows)
    (out_dir / "manifest.json").write_text(
        json.dumps(manifest, indent=2, ensure_ascii=False), encoding="utf-8"
    )
    return manifest


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("rom", type=Path)
    parser.add_argument("--out", type=Path, required=True)
    parser.add_argument("--min-string", type=int, default=6)
    args = parser.parse_args()
    if not args.rom.is_file():
        parser.error(f"ROM not found: {args.rom}")
    manifest = write_outputs(args.rom, args.out, args.min_string)
    print(json.dumps({key: manifest[key] for key in (
        "rom_size",
        "volume_count",
        "ffs_file_count",
        "module_count",
        "keyword_string_count",
        "module_string_count",
    )}, indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
