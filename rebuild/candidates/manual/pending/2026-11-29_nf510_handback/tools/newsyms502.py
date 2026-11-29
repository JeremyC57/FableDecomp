#!/usr/bin/env python3
"""newsyms502.py <batch> <wd_head> <wd_new>: name_gate like for like (R499-3b): every external symbol (DEF or UND) the new object carries
that HEAD's lacks must be a PDB name (Ego_r or FableWin name set, or the Ego_d carved set). Writes batches/<b>/evidence/NEWSYMS.tsv."""
import sys, re
from pathlib import Path
sys.path.insert(0, "/home/user/FableDecomp/tools/decomp_pipeline"); sys.dont_write_bytecode = True
import reloc_identity as RI
R = "/home/user/FableDecomp"; W = Path(__file__).resolve().parent.parent
b, wdh, wdn = sys.argv[1:4]; B = W / "batches" / b
P = set()
for fn in ("egor_pdb_names.tsv", "fablewin_pdb_names.tsv"):
    P |= {l.split("\t")[1].rstrip("\n") for l in open(f"{R}/ghidra_out/{fn}", encoding="utf-8", errors="replace") if "\t" in l}
for l in open(f"{R}/ghidra_out/egod_carved_names.tsv", encoding="utf-8", errors="replace"):
    P |= {x for x in l.rstrip("\n").split("\t") if x.startswith("?")}
def ext(o):
    secs, syms = RI.coff_read(o); return {s["name"] for s in syms.values() if s["cls"] == 2 and not s["name"].startswith(("$", ".", "__real", "??_C@"))}
out = []; n = {"PASS": 0, "FAIL": 0}
for a in (B / "rows.txt").read_text().split():
    oh = list(Path(wdh).glob(f"*/*/{a}/{a}.obj")); on = list(Path(wdn).glob(f"*/*/{a}/{a}.obj"))
    if not oh or not on: out.append((a, "FAIL", "object missing")); n["FAIL"] += 1; continue
    add = sorted(ext(on[0]) - ext(oh[0])); bad = [s for s in add if s not in P]
    v = "FAIL" if bad else "PASS"; n[v] += 1
    out.append((a, v, f"new symbols {len(add)}: " + " ".join(add)[:300] + (("; not a PDB name: " + " ".join(bad)) if bad else "")))
(B / "evidence" / "NEWSYMS.tsv").write_text("address\tverdict\tdetail\n" + "".join("\t".join(x) + "\n" for x in out))
print(n)
