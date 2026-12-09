#!/usr/bin/env python3
"""Live landing metrics -> rebuild/manifest/landed_metrics.json.

The landing tool (tools/decomp_pipeline/verify_and_land.py, also run by the Linux lane's vland.py) appends
each verified win -- grade MATCH or RELOCATION_MATCH, behaviour test PASS -- to
rebuild/oracles/auto-re-candidates.tsv and rebuild/build_candidates.ps1. Those two files are the record of what
has landed. rebuild/manifest/status.json is written only by tools/bootstrap_rebuild_tree.py (the old Windows
pipeline) and has not tracked landings since 2026-09-07, so the dashboard takes its landing counts from here.

Counts:
  catalog_rows            rows in auto-re-candidates.tsv
  known_functions         rows in rebuild/manifest/functions.tsv (catalog + gap-scan + boundary rows)
  original_functions      the original analysis catalog (agent_source not gapscan / boundary / function_partition)
  landed_known / landed_original   catalog rows inside each denominator
  genuine / retail_asm / toolchain_library / asm_bake  purity class of each landed row's source (crawl/purity.py);
                          retail_asm and toolchain_library (VC7.1 library bytes, docs/pipeline/LIBRARY_SIGNATURES.md)
                          count with the genuine rows
  library_source          genuine rows whose source is a VC7.1 compile of vendor (CRT) source that byte-matches the
                          library object retail linked: they carry `// Library: <lib>(<member>) <symbol>`
  vendor_library          the toolchain_library rows whose stub carries `// Vendor-library:` (third-party code compiled
                          from unmodified vendor source, proven by libsig/lib_verify.py; LIBRARY_SIGNATURES.md)
  vendor_source           genuine or retail_asm (hand-written) rows that carry a `// Vendor-proof:` line: the vendor build of the
                          same function equals retail (kept as written, labelled as library: owner 2026-11-08)
  split                   the same coverage per code origin, from docs/pipeline/LIBRARY_MAP.tsv (`category` column):
                          game (Fable code, including the map's "Lionhead game code" rows and everything outside the
                          map), lionhead_library (Lionhead in-house libraries: libpk/CODA audio, LHNetworkLib),
                          third_party (vendor code: zlib, LZO, Xiph, DirectShow base classes, DXUT ImeUi) and toolchain
                          (VC7.1 CRT objects and import thunks). A toolchain_library row outside every map range is
                          counted by its proof line (toolchain, or third_party for `// Vendor-library:`).
  baked_string            genuine-class rows whose code casts a retail address to a string pointer instead of spelling
                          the literal (crawl/purity.py baked_string_addresses), or that uses a made-up data symbol the
                          table binds to a retail string literal (crawl/baked_symbols.py): a separate grade, excluded from every
                          genuine figure (and from split) until fixed (owner decision 2026-11-25)
  baked_address           genuine-class rows (not baked_string) whose code types in a retail vftable / data / IAT address
                          (crawl/purity.py baked_data_addresses, keyed on rebuild/oracles/data_vas.tsv): a separate grade,
                          excluded from every genuine figure the same way (advisor decision, owner delegated, 2026-11-25)
  interior_of_parent      manifest rows that are not function starts (jump targets, fallthrough points, catch / SEH blocks)
                          inside a landed parent (rebuild/manifest/interior_rows.tsv; owner ruling 2026-12-09): counted as
                          landed through the parent, and as genuine while the parent counts as genuine; 0 bytes of their own
  landed_genuine_known / landed_genuine_original   genuine catalog rows plus the interior rows of genuine parents
  matched_bytes / matched_bytes_genuine   retail bytes covered by landed rows (catalog row lengths)
  unlanded_bytes_estimate  known functions not landed, each sized as the gap to the next known function start, capped at 64 KB (unlanded_gap_cap; unlanded_gaps_capped counts the caps)
                          (includes alignment padding and any data between functions, so it is an upper bound)
  text_bytes              retail .text VirtualSize (rebuild/manifest/text_section.json)
The catalog does not record MATCH vs RELOCATION_MATCH per row, so these counts are the two grades together.
"""
from __future__ import annotations

import csv
import json
import re
import sys

# Oracle rows hold a function's bytes as hex; RunCutsceneMacro (74,778 bytes) exceeds the csv module's 128 KiB default field limit.
csv.field_size_limit(sys.maxsize)
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools" / "decomp_pipeline"))
from crawl import purity  # noqa: E402
from crawl import baked_symbols  # noqa: E402

REBUILD = ROOT / "rebuild"


def addr(s: str) -> str:
    return s.strip().lower().replace("0x", "").zfill(8)


SPLIT_BUCKETS = ("game", "lionhead_library", "third_party", "toolchain")


def load_library_map(path=ROOT / "docs" / "pipeline" / "LIBRARY_MAP.tsv"):
    """[(start, end, bucket)] from LIBRARY_MAP.tsv (end exclusive; rows without hex bounds, e.g. `(spread)`, skipped)."""
    out = []
    if not path.exists():
        return out
    with open(path, encoding="utf-8") as f:
        for r in csv.DictReader(f, delimiter="\t"):
            try:
                lo, hi = int(r["start"], 16), int(r["end"], 16)
            except (KeyError, ValueError, TypeError):
                continue
            cat = (r.get("category") or "").strip()
            bucket = ("toolchain" if cat.startswith("Microsoft toolchain") else
                      "third_party" if cat.startswith("Third-party") else
                      "lionhead_library" if cat.startswith("Lionhead in-house") else "game")
            out.append((lo, hi, bucket))
    return out


def bucket_of(va, ranges):
    for lo, hi, b in ranges:
        if lo <= va < hi:
            return b
    return "game"


def compute_sets() -> dict:
    """The landed-row sets every figure here is built from (also used by tools/function_partition.py)."""
    catalog = {}
    with open(REBUILD / "oracles" / "auto-re-candidates.tsv", encoding="utf-8-sig") as f:
        for r in csv.DictReader(f, delimiter="\t"):
            try:
                catalog[addr(r["address"])] = int(r["length"])
            except (KeyError, ValueError):
                pass
    sources = {}
    text = (REBUILD / "build_candidates.ps1").read_text(encoding="utf-8", errors="ignore")
    for m in re.finditer(r"\[pscustomobject\]@\{(.*?)\n\s*\}", text, re.S):
        a = re.search(r"Address = '([0-9a-fA-F]{8})'", m.group(1))
        s = re.search(r"Source = '([^']*)'", m.group(1))
        if a and s:
            sources[addr(a.group(1))] = s.group(1)
    known, original = set(), set()
    starts = []
    with open(REBUILD / "manifest" / "functions.tsv", encoding="utf-8-sig") as f:
        for r in csv.DictReader(f, delimiter="\t"):
            a = addr(r["address"])
            known.add(a)
            starts.append(int(a, 16))
            if r.get("agent_source", "") not in ("gapscan", "boundary", "function_partition"):
                original.add(a)
    kinds = {}
    library_source = set()
    vendor_library, vendor_source = set(), set()
    baked_string = set()
    baked_address = set()
    missing = 0
    for a in catalog:
        rel = sources.get(a)
        p = REBUILD / "src" / "compiled" / rel if rel else None
        if p is None or not p.exists():
            alt = list((REBUILD / "src" / "compiled").glob(f"{a[:2]}/{a[2:4]}/*_{a}.cpp")) if rel is None else []
            p = alt[0] if alt else None
        if p is None or not p.exists():
            missing += 1
            kinds[a] = "missing_source"
            continue
        text_a = p.read_text(encoding="utf-8", errors="ignore")
        kinds[a] = purity.classify(text_a)
        if kinds[a] == "genuine" and re.search(r"^// Library: \S+\(.+\) \S+", text_a, re.M):
            library_source.add(a)
        if kinds[a] == "toolchain_library" and re.search(r"^//\s*Vendor-library:", text_a, re.M):
            vendor_library.add(a)
        if kinds[a] in ("genuine", "retail_asm") and re.search(r"^//\s*Vendor-proof:", text_a, re.M):
            vendor_source.add(a)
        if purity.is_genuine_kind(kinds[a]) and (purity.baked_string_addresses(text_a)
                                                 or baked_symbols.baked_symbol_names(text_a)):
            baked_string.add(a)
        elif purity.is_genuine_kind(kinds[a]) and purity.baked_data_addresses(text_a):
            baked_address.add(a)
    # grade `baked_string` (owner 2026-11-25): rows that cast a retail address to a string pointer are counted apart
    # from the genuine figures until the literal is spelled (crawl/purity.py baked_string_addresses; NF418 2026-11-25:
    # also rows that use a made-up data symbol the table binds to a retail string literal, crawl/baked_symbols.py).
    # grade `baked_address` (advisor decision, owner delegated, 2026-11-25): typed-in vftable / data / IAT addresses, the same
    # treatment (crawl/purity.py baked_data_addresses); a row with both counts as baked_string.
    genuine = {a for a, k in kinds.items() if purity.is_genuine_kind(k)} - baked_string - baked_address
    interior, interior_genuine = load_interior(catalog, genuine)
    return dict(catalog=catalog, sources=sources, known=known, original=original, starts=starts, kinds=kinds, library_source=library_source, vendor_library=vendor_library, vendor_source=vendor_source, baked_string=baked_string, baked_address=baked_address, missing=missing, genuine=genuine, interior=interior, interior_genuine=interior_genuine)


def load_interior(catalog, genuine, path=REBUILD / "manifest" / "interior_rows.tsv"):
    """Grade interior_of_parent (owner ruling 2026-12-09): {row: parent} for the rows of interior_rows.tsv that lie strictly
    inside a landed parent's extent (catalog length) and are not catalog rows themselves; the subset whose parent is genuine."""
    interior = {}
    if not path.exists():
        return interior, set()
    with open(path, encoding="utf-8") as f:
        for r in csv.DictReader((ln for ln in f if not ln.startswith("#")), delimiter="\t"):
            a, par = addr(r["address"]), addr(r["parent"])
            if a in catalog or par not in catalog:
                continue
            if int(par, 16) < int(a, 16) < int(par, 16) + catalog[par]:
                interior[a] = par
    return interior, {a for a, par in interior.items() if par in genuine}


def main() -> int:
    s = compute_sets()
    catalog, sources, known, original, starts, kinds, library_source, vendor_library, vendor_source, baked_string, baked_address, missing, genuine = (s[k] for k in ("catalog", "sources", "known", "original", "starts", "kinds", "library_source", "vendor_library", "vendor_source", "baked_string", "baked_address", "missing", "genuine"))
    interior, interior_genuine = s["interior"], s["interior_genuine"]
    landed = catalog.keys() | interior.keys()
    covered = genuine | interior_genuine
    out = {
        "catalog_rows": len(catalog),
        "known_functions": len(known),
        "original_functions": len(original),
        "landed_known": len(landed & known),
        "landed_original": len(landed & original),
        "landed_genuine_known": len(covered & known),
        "landed_genuine_original": len(covered & original),
        "interior_of_parent": len(interior),
        "interior_of_parent_known": len(interior.keys() & known),
        "interior_of_parent_original": len(interior.keys() & original),
        "genuine": sum(1 for k in kinds.values() if k == "genuine"),
        "retail_asm": sum(1 for k in kinds.values() if k == "retail_asm"),
        "toolchain_library": sum(1 for k in kinds.values() if k == "toolchain_library"),
        "asm_bake": sum(1 for k in kinds.values() if k in ("naked_asm", "emit_bake")),
        "library_source": len(library_source),
        "vendor_library": len(vendor_library),
        "vendor_source": len(vendor_source),
        "missing_source": missing,
        "matched_bytes": sum(catalog.values()),
        "matched_bytes_genuine": sum(n for a, n in catalog.items() if a in genuine),
        "baked_string": len(baked_string),
        "landed_baked_string_known": len(baked_string & known),
        "landed_baked_string_original": len(baked_string & original),
        "matched_bytes_baked_string": sum(n for a, n in catalog.items() if a in baked_string),
        "baked_address": len(baked_address),
        "landed_baked_address_known": len(baked_address & known),
        "landed_baked_address_original": len(baked_address & original),
        "matched_bytes_baked_address": sum(n for a, n in catalog.items() if a in baked_address),
    }
    starts.sort()
    ts = json.loads((REBUILD / "manifest" / "text_section.json").read_text(encoding="utf-8"))
    text_end = int(ts["virtual_address"], 16) + ts["size"]
    # Each unlanded function is sized as the gap to the next known start, capped at 64 KB: an unlanded start
    # followed by a long run of unknown bytes (0x00F3FD50 -> 0x01210A00 before 2026-10-30 was 2.95 MB) is not one
    # function, so an uncapped gap inflates the estimate; real retail functions stay well under the cap.
    gap_cap = 0x10000
    left = 0
    capped = 0
    for i, va in enumerate(starts):
        a = f"{va:08x}"
        if a in catalog or a in interior:
            continue
        nxt = starts[i + 1] if i + 1 < len(starts) else text_end
        gap = max(0, min(nxt, text_end) - va)
        if gap_cap and gap > gap_cap:
            gap = gap_cap
            capped += 1
        left += gap
    out["unlanded_bytes_estimate"] = left
    # code origin split (docs/pipeline/LIBRARY_MAP.tsv)
    ranges = load_library_map()
    split = {b: dict(known=0, landed=0, landed_genuine=0, matched_bytes_genuine=0, unlanded_bytes_estimate=0)
             for b in SPLIT_BUCKETS}
    by_grade = 0
    for i, va in enumerate(starts):
        a = f"{va:08x}"
        b = bucket_of(va, ranges)
        if b == "game" and kinds.get(a) == "toolchain_library":
            b = "third_party" if a in vendor_library else "toolchain"
            by_grade += 1
        d = split[b]
        d["known"] += 1
        if a in interior:
            d["landed"] += 1
            d["landed_genuine"] += a in interior_genuine
        elif a in catalog:
            d["landed"] += 1
            if a in genuine:
                d["landed_genuine"] += 1
                d["matched_bytes_genuine"] += catalog[a]
        else:
            nxt = starts[i + 1] if i + 1 < len(starts) else text_end
            d["unlanded_bytes_estimate"] += min(max(0, min(nxt, text_end) - va), gap_cap)
    out["split"] = split
    out["split_toolchain_by_grade"] = by_grade
    out["unlanded_gap_cap"] = gap_cap
    out["unlanded_gaps_capped"] = capped
    out["text_bytes"] = ts["size"]
    dest = REBUILD / "manifest" / "landed_metrics.json"
    dest.write_text(json.dumps(out, indent=2) + "\n", encoding="utf-8")
    print(json.dumps(out, indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
