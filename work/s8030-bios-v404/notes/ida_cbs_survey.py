#!/usr/bin/env python3
"""Find CBS setup code paths that reference selected HII string IDs."""

from __future__ import annotations

import json
import os
import traceback

import ida_auto
import ida_funcs
import ida_ida
import ida_nalt
import idautils
import idc


TARGET_STRINGS = {
    1014: "PPT Limit",
    1016: "TDC Limit",
    1018: "EDC Limit",
    1047: "Package Power Limit Control",
    1049: "Package Power Limit",
    1075: "HSMP Support",
    1092: "DF PState Mode Select",
    1093: "DF PState Mode help",
    1094: "DF PState Mode Normal",
    1095: "DF PState Mode Limit Highest",
    1096: "DF PState Mode Limit All",
    1097: "DF PState FClk Limit",
    1098: "DF PState fixed override",
}


def source_path() -> str:
    try:
        return ida_nalt.get_input_file_path()
    except Exception:
        return idc.get_idb_path()


def operand_immediates(ea: int) -> list[int]:
    values = []
    try:
        if not idc.decode_insn(ea):
            return values
        for index in range(6):
            op_type = idc.get_operand_type(ea, index)
            if op_type in (
                idc.o_imm,
                idc.o_mem,
                idc.o_displ,
                idc.o_near,
                idc.o_far,
            ):
                values.append(int(idc.get_operand_value(ea, index)))
    except Exception:
        pass
    return values


def main() -> None:
    ida_auto.auto_wait()
    source = source_path()
    output = source + ".ida_cbs_survey.json"
    decompiled_dir = source + ".ida_cbs_decompiled"
    os.makedirs(decompiled_dir, exist_ok=True)

    findings = []
    target_funcs: set[int] = set()
    for func_ea in idautils.Functions():
        func = ida_funcs.get_func(func_ea)
        if not func:
            continue
        for ea in idautils.Heads(func.start_ea, func.end_ea):
            hits = sorted(set(operand_immediates(ea)) & set(TARGET_STRINGS))
            if not hits:
                continue
            target_funcs.add(func.start_ea)
            findings.append({
                "func_start": int(func.start_ea),
                "func_name": idc.get_func_name(func.start_ea),
                "ea": int(ea),
                "disasm": idc.generate_disasm_line(ea, 0),
                "ids": hits,
                "labels": [TARGET_STRINGS[item] for item in hits],
            })

    decompiled = []
    try:
        import ida_hexrays
        ida_hexrays.init_hexrays_plugin()
        for func_ea in sorted(target_funcs):
            try:
                cfunc = ida_hexrays.decompile(func_ea)
                if not cfunc:
                    continue
                text = str(cfunc)
                path = os.path.join(
                    decompiled_dir,
                    f"{func_ea:016X}_{idc.get_func_name(func_ea)}.c",
                )
                with open(path, "w", encoding="utf-8") as out:
                    out.write(text)
                decompiled.append({
                    "func_start": func_ea,
                    "func_name": idc.get_func_name(func_ea),
                    "path": path,
                })
            except Exception as exc:
                decompiled.append({
                    "func_start": func_ea,
                    "func_name": idc.get_func_name(func_ea),
                    "error": str(exc),
                })
    except Exception as exc:
        decompiled.append({"error": repr(exc)})

    result = {
        "source": source,
        "imagebase": ida_nalt.get_imagebase(),
        "entry": ida_ida.inf_get_start_ea(),
        "finding_count": len(findings),
        "target_function_count": len(target_funcs),
        "findings": findings,
        "decompiled": decompiled,
    }
    with open(output, "w", encoding="utf-8") as out:
        json.dump(result, out, indent=2, ensure_ascii=False)
    print(
        f"IDA_CBS_SURVEY={output} FINDINGS={len(findings)} "
        f"FUNCTIONS={len(target_funcs)}"
    )
    idc.qexit(0)


if __name__ == "__main__":
    try:
        main()
    except Exception:
        traceback.print_exc()
        idc.qexit(1)
