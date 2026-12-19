#!/usr/bin/env python3
"""Locate selected HII questions by prompt string ID and decode their options/defaults."""

from __future__ import annotations

import argparse
import json
from pathlib import Path


OP_ONE_OF = 0x05
OP_CHECKBOX = 0x06
OP_NUMERIC = 0x07
OP_ONE_OF_OPTION = 0x09
OP_MINMAX = 0x0B
OP_END = 0x29
OP_DEFAULT = 0x5B
OP_VALUE = 0x5D


def u16(raw: bytes, offset: int) -> int:
    return int.from_bytes(raw[offset : offset + 2], "little")


def u24(raw: bytes, offset: int) -> int:
    return int.from_bytes(raw[offset : offset + 3], "little")


def op_header(raw: bytes, offset: int) -> tuple[int, int, bool, int] | None:
    if offset + 2 > len(raw):
        return None
    opcode = raw[offset]
    len_scope = raw[offset + 1]
    length = len_scope & 0x7F
    scope = bool(len_scope & 0x80)
    header_size = 2
    if length == 0x7F:
        if offset + 5 > len(raw):
            return None
        length = u24(raw, offset + 2)
        header_size = 5
    if length < header_size or offset + length > len(raw):
        return None
    return opcode, length, scope, header_size


def decode_default(type_id: int, payload: bytes) -> object:
    try:
        if type_id == 0 and len(payload) >= 1:
            return payload[0]
        if type_id == 1 and len(payload) >= 2:
            return int.from_bytes(payload[:2], "little")
        if type_id == 2 and len(payload) >= 4:
            return int.from_bytes(payload[:4], "little")
        if type_id == 3 and len(payload) >= 8:
            return int.from_bytes(payload[:8], "little")
        if type_id == 4 and len(payload) >= 1:
            return bool(payload[0])
    except Exception:
        return None
    return payload.hex()


def parse_question(raw: bytes, offset: int, strings: dict[int, str]) -> dict[str, object]:
    header = op_header(raw, offset)
    if header is None:
        raise ValueError("bad question header")
    opcode, length, scope, header_size = header
    payload = raw[offset + header_size : offset + length]
    if len(payload) < 11:
        raise ValueError("short question payload")
    prompt_id = u16(payload, 0)
    result = {
        "offset": offset,
        "offset_hex": f"0x{offset:X}",
        "opcode": opcode,
        "length": length,
        "scope": scope,
        "prompt_id": prompt_id,
        "prompt": strings.get(prompt_id, ""),
        "help_id": u16(payload, 2),
        "help": strings.get(u16(payload, 2), ""),
        "question_id": u16(payload, 4),
        "var_store_id": u16(payload, 6),
        "var_store_info": u16(payload, 8),
        "question_flags": payload[10],
        "options": [],
        "defaults": [],
        "minmax": [],
        "child_ops": [],
    }
    cursor = offset + length
    end = min(len(raw), cursor + 2048)
    depth = 1 if scope else 0
    while cursor < end:
        child = op_header(raw, cursor)
        if child is None:
            break
        child_opcode, child_length, child_scope, child_header_size = child
        child_payload = raw[cursor + child_header_size : cursor + child_length]
        result["child_ops"].append({
            "offset": cursor,
            "offset_hex": f"0x{cursor:X}",
            "opcode": child_opcode,
            "length": child_length,
            "scope": child_scope,
            "payload_hex": child_payload.hex(),
        })
        if child_opcode == OP_END:
            depth -= 1
            cursor += child_length
            if depth <= 0:
                break
            continue
        if child_opcode == OP_ONE_OF_OPTION and len(child_payload) >= 5:
            string_id = u16(child_payload, 0)
            result["options"].append({
                "offset": cursor,
                "string_id": string_id,
                "text": strings.get(string_id, ""),
                "flags": child_payload[2],
                "value": u16(child_payload, 3),
            })
        elif child_opcode == OP_DEFAULT and len(child_payload) >= 3:
            default_id = u16(child_payload, 0)
            type_id = child_payload[2]
            result["defaults"].append({
                "offset": cursor,
                "default_id": default_id,
                "type_id": type_id,
                "value": decode_default(type_id, child_payload[3:]),
                "payload_hex": child_payload.hex(),
            })
        elif child_opcode == OP_MINMAX and child_payload:
            result["minmax"].append({
                "offset": cursor,
                "payload_hex": child_payload.hex(),
            })
        if child_scope:
            depth += 1
        cursor += child_length
    return result


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("file", type=Path)
    parser.add_argument("--strings-json", type=Path, required=True)
    parser.add_argument("--prompt-id", type=int, action="append", required=True)
    parser.add_argument("--out", type=Path, required=True)
    args = parser.parse_args()
    raw = args.file.read_bytes()
    rows = json.loads(args.strings_json.read_text(encoding="utf-8"))
    strings = {int(row["string_id"]): str(row["text"]) for row in rows}
    targets = set(args.prompt_id)
    results = []
    for offset in range(0, len(raw) - 2):
        if raw[offset] not in (OP_ONE_OF, OP_CHECKBOX, OP_NUMERIC):
            continue
        header = op_header(raw, offset)
        if header is None:
            continue
        _, _, _, header_size = header
        if offset + header_size + 2 > len(raw):
            continue
        prompt_id = u16(raw, offset + header_size)
        if prompt_id not in targets:
            continue
        try:
            results.append(parse_question(raw, offset, strings))
        except Exception as exc:
            results.append({
                "offset": offset,
                "offset_hex": f"0x{offset:X}",
                "prompt_id": prompt_id,
                "error": str(exc),
            })
    args.out.write_text(json.dumps(results, indent=2, ensure_ascii=False), encoding="utf-8")
    print(f"WROTE {args.out} questions={len(results)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
