#!/usr/bin/env python3
"""Parse the AMD CBS HII string and IFR packages."""

from __future__ import annotations

import argparse
import json
from pathlib import Path


OP_FORM = 0x01
OP_SUBTITLE = 0x02
OP_ONE_OF = 0x05
OP_CHECKBOX = 0x06
OP_NUMERIC = 0x07
OP_ONE_OF_OPTION = 0x09
OP_END = 0x10


def u16(raw: bytes, offset: int) -> int:
    return int.from_bytes(raw[offset : offset + 2], "little")


def u24(raw: bytes, offset: int) -> int:
    return int.from_bytes(raw[offset : offset + 3], "little")


def parse_strings(path: Path) -> dict[int, str]:
    rows = json.loads(path.read_text(encoding="utf-8"))
    return {int(row["string_id"]): str(row["text"]) for row in rows}


def find_forms_packages(raw: bytes, string_package_start: int) -> list[dict[str, int]]:
    candidates = []
    for offset in range(0, string_package_start):
        package_type = raw[offset + 3]
        if package_type != 0x02:
            continue
        length = u24(raw, offset)
        end = offset + 4 + length
        if 0 <= string_package_start - end <= 0x1000 and 16 <= length <= len(raw):
            candidates.append({
                "offset": offset,
                "length": length,
                "end": end,
            })
    return candidates


def parse_ifr(
    raw: bytes,
    start: int,
    end: int,
    strings: dict[int, str],
) -> list[dict[str, object]]:
    questions = []
    cursor = start
    current = None
    while cursor + 2 <= end:
        opcode = raw[cursor]
        len_scope = raw[cursor + 1]
        length = len_scope & 0x7F
        scope = bool(len_scope & 0x80)
        extended = False
        if length == 0x7F and cursor + 5 <= end:
            length = u24(raw, cursor + 2)
            header_size = 5
            extended = True
        else:
            header_size = 2
        if length < header_size or cursor + length > end:
            break
        payload = raw[cursor + header_size : cursor + length]

        if opcode == OP_FORM and len(payload) >= 4:
            questions.append({
                "kind": "form",
                "offset": cursor,
                "form_id": u16(payload, 0),
                "title_id": u16(payload, 2),
                "title": strings.get(u16(payload, 2), ""),
            })
            current = None
        elif opcode in (OP_ONE_OF, OP_CHECKBOX, OP_NUMERIC) and len(payload) >= 11:
            question = {
                "kind": {
                    OP_ONE_OF: "one_of",
                    OP_CHECKBOX: "checkbox",
                    OP_NUMERIC: "numeric",
                }[opcode],
                "offset": cursor,
                "scope": scope,
                "prompt_id": u16(payload, 0),
                "help_id": u16(payload, 2),
                "question_id": u16(payload, 4),
                "var_store_id": u16(payload, 6),
                "var_store_info": u16(payload, 8),
                "flags": payload[10],
                "prompt": strings.get(u16(payload, 0), ""),
                "help": strings.get(u16(payload, 2), ""),
                "options": [],
            }
            questions.append(question)
            current = question if scope else None
        elif opcode == OP_ONE_OF_OPTION and len(payload) >= 5:
            option = {
                "offset": cursor,
                "string_id": u16(payload, 0),
                "flags": payload[2],
                "value": u16(payload, 3),
                "text": strings.get(u16(payload, 0), ""),
            }
            if current is not None:
                current["options"].append(option)
            else:
                questions.append({"kind": "orphan_option", **option})
        elif opcode == OP_SUBTITLE and len(payload) >= 2:
            questions.append({
                "kind": "subtitle",
                "offset": cursor,
                "text_id": u16(payload, 0),
                "text": strings.get(u16(payload, 0), ""),
            })
        elif opcode == OP_END:
            current = None

        cursor += length
        if extended:
            # The extended length includes the full header.
            pass
    return questions


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("file", type=Path)
    parser.add_argument("--string-package", type=lambda value: int(value, 0), required=True)
    parser.add_argument("--strings-json", type=Path, required=True)
    parser.add_argument("--out", type=Path, required=True)
    args = parser.parse_args()
    raw = args.file.read_bytes()
    strings = parse_strings(args.strings_json)
    packages = find_forms_packages(raw, args.string_package)
    output = {"packages": []}
    for package in packages:
        items = parse_ifr(raw, package["offset"] + 4, package["end"], strings)
        output["packages"].append({
            **package,
            "items": items,
        })
    args.out.write_text(json.dumps(output, indent=2, ensure_ascii=False), encoding="utf-8")
    print(
        f"WROTE {args.out} packages={len(packages)} "
        f"items={sum(len(package['items']) for package in output['packages'])}"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
