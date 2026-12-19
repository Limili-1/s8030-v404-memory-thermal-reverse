#!/usr/bin/env python3
"""IDA batch survey for an extracted UEFI module."""

from __future__ import annotations

import json
import os
import traceback

import ida_auto
import ida_bytes
import ida_funcs
import ida_ida
import ida_nalt
import ida_segment
import idautils
import idc


KEY_TERMS = [
    "Dram Temp Controlled Refresh Enable",
    "Dimm Sensor Fine Grain Mode",
    "Mem Bus Freq Limit",
    "Dram Double Refresh Rate",
    "Odts Cmd Throt Enable",
    "Odts Cmd Throt Cycle",
    "Chipsel/Bank Interleave",
    "DF PState Mode Select",
    "DF PState FClk Limit",
    "EDC Control",
    "PPT Limit",
    "TDC Limit",
    "Package Power Limit",
    "HSMP Support",
    "PROCHOT",
    "THERMAL",
    "FEATURE_FCLK_DPM",
    "FEATURE_DF_CSTATES",
    "FEATURE_PPT",
    "FEATURE_TDC",
    "FEATURE_EDC",
    "SmuFixupPlatformConfigSP3",
    "Setting PcdSmuFeatureControlDefines",
    "DF CSTATE",
    "PcdAmdNbioLclkDpmLevel",
    "Critical Temperature",
    "Temperature Hysteresis",
    "APCB_TOKEN_UID_WORKLOAD_PROFILE",
]

RAW_TERMS = [
    "Dram Temp Controlled Refresh Enable",
    "Dimm Sensor Fine Grain Mode",
    "Mem Bus Freq Limit",
    "Dram Double Refresh Rate",
    "Odts Cmd Throt Enable",
    "Odts Cmd Throt Cycle",
    "Chipsel/Bank Interleave",
    "DDR4 ODT",
    "Temperature",
    "Thermal",
    "Throttle",
    "PROCHOT",
]


def read_string(ea: int) -> str:
    try:
        value = idc.get_strlit_contents(ea, -1, idc.STRTYPE_C_16)
        if value:
            return value.decode("utf-8", errors="replace")
    except Exception:
        pass
    try:
        value = idc.get_strlit_contents(ea, -1, idc.STRTYPE_C)
        if value:
            return value.decode("utf-8", errors="replace")
    except Exception:
        pass
    try:
        length = ida_bytes.get_max_strlit_length(ea, idc.STRTYPE_C_16)
        if length > 0:
            return ida_bytes.get_strlit_contents(ea, length, idc.STRTYPE_C_16).decode(
                "utf-8", errors="replace"
            )
    except Exception:
        pass
    return ""


def get_source_file() -> str:
    try:
        return ida_nalt.get_input_file_path()
    except Exception:
        return idc.get_idb_path()


def find_raw_hits(source: str) -> list[dict[str, object]]:
    with open(source, "rb") as source_file:
        raw = source_file.read()
    output = []
    for term in RAW_TERMS:
        encoded_forms = [
            ("ascii", term.encode("ascii", errors="ignore")),
            ("utf16le", term.encode("utf-16le")),
        ]
        for encoding, needle in encoded_forms:
            start = 0
            while needle:
                offset = raw.find(needle, start)
                if offset < 0:
                    break
                ea = ida_nalt.get_imagebase() + offset
                refs = []
                for xref in idautils.XrefsTo(ea, 0):
                    func = ida_funcs.get_func(xref.frm)
                    refs.append({
                        "from": int(xref.frm),
                        "to": int(xref.to),
                        "type": int(xref.type),
                        "func_start": int(func.start_ea) if func else 0,
                        "func_name": idc.get_func_name(func.start_ea) if func else "",
                    })
                output.append({
                    "term": term,
                    "encoding": encoding,
                    "file_offset": offset,
                    "ea": ea,
                    "xrefs": refs,
                })
                start = offset + max(1, len(needle))
    return output


def main() -> None:
    ida_auto.auto_wait()
    source = get_source_file()
    output = source + ".ida_survey.json"
    decompiled_dir = source + ".ida_decompiled"
    os.makedirs(decompiled_dir, exist_ok=True)

    segments = []
    for seg_ea in idautils.Segments():
        seg = ida_segment.getseg(seg_ea)
        segments.append({
            "start": seg.start_ea,
            "end": seg.end_ea,
            "name": ida_segment.get_segm_name(seg),
            "class": ida_segment.get_segm_class(seg),
            "perm": int(seg.perm),
            "bitness": int(seg.bitness),
        })

    functions = []
    for ea in idautils.Functions():
        func = ida_funcs.get_func(ea)
        functions.append({
            "start": ea,
            "end": func.end_ea if func else ea,
            "name": idc.get_func_name(ea),
            "flags": int(func.flags) if func else 0,
        })

    strings = []
    key_hits = []
    for item in idautils.Strings():
        ea = int(item.ea)
        text = str(item)
        strings.append({
            "ea": ea,
            "length": int(item.length),
            "type": int(item.strtype),
            "text": text,
        })
        lower = text.lower()
        hits = [term for term in KEY_TERMS if term.lower() in lower]
        if not hits:
            continue
        refs = []
        for xref in idautils.XrefsTo(ea, 0):
            func = ida_funcs.get_func(xref.frm)
            refs.append({
                "from": int(xref.frm),
                "to": int(xref.to),
                "type": int(xref.type),
                "func_start": int(func.start_ea) if func else 0,
                "func_name": idc.get_func_name(func.start_ea) if func else "",
            })
        key_hits.append({
            "ea": ea,
            "text": text,
            "hits": hits,
            "xrefs": refs,
        })

    decompiled = {}
    try:
        import ida_hexrays
        if ida_hexrays.init_hexrays_plugin():
            all_funcs = sorted(function["start"] for function in functions)
            for func_ea in all_funcs:
                try:
                    cfunc = ida_hexrays.decompile(func_ea)
                    if cfunc is None:
                        continue
                    text = str(cfunc)
                    decompiled[str(func_ea)] = text
                    path = os.path.join(decompiled_dir, f"{func_ea:016X}_{idc.get_func_name(func_ea)}.c")
                    with open(path, "w", encoding="utf-8") as out:
                        out.write(text)
                except Exception as exc:
                    decompiled[str(func_ea)] = f"ERROR: {exc}"
    except Exception as exc:
        decompiled["_error"] = repr(exc)

    result = {
        "source": source,
        "processor": idc.get_inf_attr(idc.INF_PROCNAME),
        "imagebase": ida_nalt.get_imagebase(),
        "entry": ida_ida.inf_get_start_ea(),
        "is_64bit": bool(ida_ida.inf_is_64bit()),
        "segments": segments,
        "functions": functions,
        "strings": strings,
        "key_hits": key_hits,
        "raw_key_hits": find_raw_hits(source),
        "decompiled_function_count": len([k for k in decompiled if not k.startswith("_")]),
    }
    with open(output, "w", encoding="utf-8") as out:
        json.dump(result, out, indent=2, ensure_ascii=False)
    print(f"IDA_SURVEY={output}")
    print(f"FUNCTIONS={len(functions)} STRINGS={len(strings)} KEY_HITS={len(key_hits)}")
    idc.qexit(0)


if __name__ == "__main__":
    try:
        main()
    except Exception:
        traceback.print_exc()
        idc.qexit(1)
