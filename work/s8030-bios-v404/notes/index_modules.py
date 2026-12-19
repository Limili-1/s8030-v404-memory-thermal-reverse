#!/usr/bin/env python3
"""Index extracted UEFI modules and memory/thermal-control strings."""

from __future__ import annotations

import csv
import hashlib
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import uefi_extract as ue


KEYWORDS = sorted(set(ue.MEMORY_KEYWORDS + [
    "MCT",
    "MCTL",
    "DimmTemp",
    "Dimm Temperature",
    "TSOD",
    "MEMHOT",
    "PROCHOT",
    "ThermalThrottle",
    "Throttle",
    "PPT",
    "TDC",
    "EDC",
    "DPMS",
    "DPM",
    "MCLK",
    "UCLK",
    "FCLK",
    "MemClk",
    "MemoryClock",
    "PowerDown",
    "PD",
    "GearDown",
    "Cmd2T",
    "CommandRate",
    "Refresh",
    "Temp",
    "Temperature",
    "Thermal",
    "Hot",
    "Trip",
    "Limit",
    "Ceiling",
    "Floor",
    "Margin",
    "Threshold",
]), key=str.lower)


def sha256(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open("rb") as source:
        for chunk in iter(lambda: source.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()


def main() -> int:
    if len(sys.argv) != 3:
        print("usage: index_modules.py <uefi_extract_dir> <output_dir>")
        return 2
    extract_dir = Path(sys.argv[1]).resolve()
    out_dir = Path(sys.argv[2]).resolve()
    out_dir.mkdir(parents=True, exist_ok=True)
    modules = sorted((extract_dir / "modules").glob("*.efi"))
    modules += sorted((extract_dir / "decompressed" / "modules").glob("*.efi"))

    module_rows: list[dict[str, object]] = []
    string_rows: list[dict[str, object]] = []
    keyword_rows: list[dict[str, object]] = []
    for module in modules:
        raw = module.read_bytes()
        relative = str(module.relative_to(extract_dir)).replace("\\", "/")
        module_rows.append({
            "module": relative,
            "size": len(raw),
            "sha256": sha256(module),
            "magic": raw[:2].decode("ascii", errors="replace"),
        })
        for offset, encoding, text in ue.extract_strings(raw, 5):
            lower = text.lower()
            hits = [keyword for keyword in KEYWORDS if keyword.lower() in lower]
            base_row = {
                "module": relative,
                "offset": offset,
                "offset_hex": f"0x{offset:X}",
                "encoding": encoding,
                "text": text,
            }
            string_rows.append(base_row)
            if hits:
                keyword_rows.append({**base_row, "keywords": ",".join(hits)})

    with (out_dir / "all_modules.csv").open("w", newline="", encoding="utf-8") as out:
        writer = csv.DictWriter(out, fieldnames=["module", "size", "sha256", "magic"])
        writer.writeheader()
        writer.writerows(module_rows)
    with (out_dir / "all_module_strings.tsv").open("w", newline="", encoding="utf-8") as out:
        writer = csv.DictWriter(
            out,
            delimiter="\t",
            fieldnames=["module", "offset", "offset_hex", "encoding", "text"],
        )
        writer.writeheader()
        writer.writerows(string_rows)
    with (out_dir / "memory_thermal_strings.tsv").open("w", newline="", encoding="utf-8") as out:
        writer = csv.DictWriter(
            out,
            delimiter="\t",
            fieldnames=["module", "offset", "offset_hex", "encoding", "keywords", "text"],
        )
        writer.writeheader()
        writer.writerows(keyword_rows)

    module_hits: dict[str, dict[str, object]] = {}
    for row in keyword_rows:
        name = str(row["module"])
        module_hits.setdefault(name, {"module": name, "hits": 0, "keywords": set()})
        module_hits[name]["hits"] = int(module_hits[name]["hits"]) + 1
        module_hits[name]["keywords"].update(str(row["keywords"]).split(","))
    ranked = sorted(module_hits.values(), key=lambda item: (-int(item["hits"]), str(item["module"])))
    with (out_dir / "memory_module_ranking.csv").open("w", newline="", encoding="utf-8") as out:
        writer = csv.DictWriter(out, fieldnames=["module", "hits", "keywords"])
        writer.writeheader()
        for row in ranked:
            writer.writerow({
                "module": row["module"],
                "hits": row["hits"],
                "keywords": ",".join(sorted(row["keywords"], key=str.lower)),
            })

    summary = {
        "modules": len(modules),
        "module_strings": len(string_rows),
        "memory_thermal_strings": len(keyword_rows),
        "modules_with_hits": len(ranked),
    }
    (out_dir / "summary.json").write_text(
        json.dumps(summary, indent=2),
        encoding="utf-8",
    )
    print(json.dumps(summary, indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
