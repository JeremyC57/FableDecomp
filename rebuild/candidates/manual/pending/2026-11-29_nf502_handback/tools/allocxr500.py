#!/usr/bin/env python3
"""allocxr500.py <batch...> (NF500, R499-2): allocxr499 with the re-emit gate. For every ACCEPT alloc row: (a) the constructor call's
retail target reads agree_pdb ??0X@@ in the tracker AND the relocation symbol the new object binds there string-equals that constructor's
self (reloc_symbol == target_self); (b) every other relocation of the leaf that lands on an agree_pdb address binds that address's self
(the R499-2 lesson: a callee split no table line shows); (c) no constructor address twice (R499-2) across the batch rows and the
landed NF499 alloc rows (2026-11-29_landing_nf499_{p1,b2,b3}: the constructor address read from the landed source). Objects: work/wd_<b>n. Writes batches/<b>/evidence/alloc_xr.tsv."""
import sys, os, re, json, subprocess, collections
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
rec = json.load(open(os.environ.get("REC500", W + "/work/trk_pre/rec.json")))
import glob
R = "/home/user/FableDecomp"
ps = open(f"{R}/rebuild/build_candidates.ps1", encoding="utf-8-sig", errors="replace").read(); ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk)); a_ = kv.get("Address", "").lower()
    if a_ and kv.get("Source"): ent[a_] = kv
def ctor_of(src):
    m = re.search(r"constructor @ 0x([0-9A-Fa-f]{8})", src) or re.search(r"\b(?:class|struct)\s+(\w+)[\s\S]*?\b\1\s*\([^)]*\)\s*;[^\n]*?0x([0-9A-Fa-f]{8})", src)
    return (m.group(m.lastindex)).lower() if m else ""
landed = {}
for d in glob.glob(f"{R}/rebuild/candidates/manual/batches/2026-11-29_landing_nf499_[pb]*"):
    for a_ in open(f"{d}/rows.txt").read().split():
        if a_ in ent: landed[a_] = ctor_of(open(f"{R}/rebuild/src/compiled/{ent[a_]['Source']}", encoding="utf-8", errors="replace").read())
for b in sys.argv[1:]:
    B = f"{W}/batches/{b}"; out = []; bad = 0
    src = open(f"{B}/RESULTS.tsv").read().splitlines()[1:] if os.path.exists(f"{B}/RESULTS.tsv") else \
          ["\t".join([x.split("\t")[0], "ACCEPT"] + x.split("\t")[1:3]) for x in open(f"{B}/selfren.tsv").read().splitlines() if x]   # before finish
    for l in src:
        f = l.split("\t")
        if f[1] != "ACCEPT" or not f[3].startswith("?Alloc@"): continue
        a = f[0]; X = re.match(r"\?Alloc@(\w+)@@", f[3]).group(1)
        obj = f"{W}/work/wd_{b}" + os.environ.get("XR_SIDE", "n") + f"/{a[:2]}/{a[2:4]}/{a}/{a}.obj"
        x = subprocess.run(["python3", f"{W}/tools/nf.py", "xr", a, obj], capture_output=True, text=True).stdout
        rl = [ln.split("\t") for ln in x.splitlines() if ln.count("\t") >= 2]
        ct = [r for r in rl if r[1].startswith("??0")]
        v = "BAD no constructor relocation"
        if len(ct) == 1:
            t, sym = ct[0][0], ct[0][1]; r = rec.get(t, {})
            ok = sym.startswith(f"??0{X}@@") and r.get("status") == "agree_pdb" and r.get("self_leaf") == sym
            v = ("OK" if ok else "BAD") + f"\t{t}\t{sym}\t{r.get('status')}\t{r.get('self_leaf')}"
        oth = [f"{t}:{s}!={rec[t].get('self_leaf')}" for t, s, *_ in rl if rec.get(t, {}).get("status") == "agree_pdb" and rec[t].get("self_leaf") != s]
        if oth and v.startswith("OK"): v = "BAD" + v[2:]
        v += "\t" + (";".join(oth) or "-")
        out.append([a, X, v])
    seen = collections.Counter([c for c in landed.values() if c] + [r[2].split("\t")[1] for r in out if "\t" in r[2]])
    for r in out:
        ct = r[2].split("\t")[1] if "\t" in r[2] else ""
        if ct and seen[ct] > 1 and r[2].startswith("OK"): r[2] = "BAD" + r[2][2:] + f"\tconstructor 0x{ct} also called by another alloc row"
    out = [f"{a}\t{X}\t{v}" for a, X, v in out]; bad = sum(1 for l in out if "\tBAD" in l)
    print(b, "landed alloc rows read", len(landed), "with a constructor", sum(1 for c in landed.values() if c))
    open(f"{B}/evidence/alloc_xr" + ("" if os.environ.get("XR_SIDE", "n") == "n" else "_control_" + os.environ["XR_SIDE"]) + ".tsv", "w").write("address\tclass\tverdict\tretail_call_target\treloc_symbol\ttarget_status\ttarget_self\tother_callee_mismatches\n" + "\n".join(out) + "\n")
    print(b, "alloc rows", len(out), "BAD", bad)
