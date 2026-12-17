#!/usr/bin/env python3
"""catalog_labels.py OUT.tsv: a labels file (address, name, evidence) for apply_labels.py, built from naming/status/NAMES.tsv.

PLAN5 section 5.1 / TRUTH X9: an agreed record (agree_pdb / agree_std / agree_descriptive / agree_proc) whose catalog name is still a
stand-in (NAMES.tsv column catalog_standin = y) gets the qualified name of its agreed symbol, derived the way
tools/sync_catalog_names.py derives it (llvm-undname, no return / access / convention, class keywords dropped). Records whose symbol
neither undname nor the in-tree demangler (NAMES.tsv column name) can read are reported on stderr and left out. Run naming_status.py first; then
    python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/apply_labels.py OUT.tsv
"""
import os, sys
ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), *[".."] * 6))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import sync_catalog_names as scn

def main(out):
    p = os.path.join(ROOT, "rebuild", "candidates", "manual", "naming", "status", "NAMES.tsv")
    rows = [l.split("\t") for l in open(p, encoding="utf-8").read().splitlines()]
    h = rows[0]; ix = {c: i for i, c in enumerate(h)}
    want = [r for r in rows[1:] if r[ix["catalog_standin"]] == "y" and r[ix["symbol"]]]
    dem = scn.demangle(sorted({r[ix["symbol"]] for r in want}))
    lines, miss = [], []
    for r in want:
        a, s = r[ix["address"]], r[ix["symbol"]]
        q = scn.qualified(dem[s]) if s in dem else None
        if not q and r[ix["name"]]:   # undname rejects it (an extern "C" name, `?A0x` anonymous scope): the in-tree demangler's name
            q = scn.KEYWORDS.sub("", r[ix["name"]]).replace(",", ", ").replace(" *", "*").replace("*", " *").replace("  ", " ")
        if not q: miss.append(a); continue
        ev = "NAMES.tsv %s (basis %s%s): agreed symbol %s" % (r[ix["status"]], r[ix["basis"]],
             (", PDB sets " + r[ix["pdb_sets"]]) if r[ix["pdb_sets"]] else "", s)
        lines.append("%s\t%s\t%s\n" % (a, q, ev))
    with open(out, "w", encoding="utf-8", newline="\n") as o:
        o.write("address\tname\tevidence\n" + "".join(lines))
    print("%d labels, %d left out (no demangling): %s" % (len(lines), len(miss), " ".join(miss)), file=sys.stderr)

if __name__ == "__main__":
    main(sys.argv[1])
