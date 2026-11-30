#!/usr/bin/env python3
"""calleegate502.py <batch> <wd_head> <wd_new> <rec.json>: two gates per row from the vland objects (no compile).
  callee (R499-2): the leaf's relocations by reloc_identity.check (addend subtracted, $SG / section symbols skipped) on HEAD and new; every
         (symbol, retail target) pair the new object has that HEAD's lacks must be the target's own tracker self (self_leaf, or its PDB
         spelling when the target is agree_pdb); pairs equal to HEAD's are HEAD debt, not created here.
  definers: the set of `??_7` / `??_G` / `??_E` symbols the object DEFINES, HEAD v new: equal under the unit's renames (a class moved into
         its PDB scope renames its own tables: the renamed set must equal HEAD's with the scope added, nothing else). Planted control: the
         new set plus a fake `??_7CPlanted@@6B@` must flag.
Writes batches/<b>/evidence/CALLEE.tsv, DEFINERS.tsv and prints the counts."""
import sys, os, json, re, collections
from pathlib import Path
sys.path.insert(0, "/home/user/FableDecomp/tools/decomp_pipeline")
sys.dont_write_bytecode = True
import reloc_identity as RI, verify_and_land as V
W = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(W / "tools")); import witness501 as WI
b, wdh, wdn, recp = sys.argv[1:5]; B = W / "batches" / b
rec = json.load(open(recp))
ren = [l.split("\t") for l in (B / "renames.tsv").read_text().splitlines() if l]
rows = (B / "rows.txt").read_text().split()
def objof(wd, a):
    p = Path(wd) / a[:2] / a[2:4] / a / (a + ".obj"); return p if p.exists() else None
def leafbytes(obj, leaf, n):
    secs, syms = RI.coff_read(obj)
    for s in syms.values():
        if s["name"] == leaf and s["sec"] > 0: return secs[s["sec"] - 1]["data"][s["value"]:s["value"] + n]
    return None
def pairs(obj, leaf, a, retail):
    built = leafbytes(obj, leaf, len(retail))
    hard, warn, pr = RI.check("/home/user/FableDecomp", V.OBJDUMP, obj, leaf, a, retail, built=built)
    return {(s, "%08x" % t) for o, k, s, t in pr}, warn
def defs(obj):
    secs, syms = RI.coff_read(obj)
    return {s["name"] for s in syms.values() if s["sec"] > 0 and s["cls"] == 2 and s["name"][:4] in ("??_7", "??_G", "??_E")}
def self_of(t):
    r = rec.get(t, {}); return r.get("pdb_spelling") if r.get("status") == "agree_pdb" else (r.get("self_leaf") or "")
cg, dg = [], []; cnt = collections.Counter()
for a in rows:
    old = next((x[1] for x in ren if x[0] == a), ""); new = next((x[2] for x in ren if x[0] == a), "")
    sp = WI.row_spec(a); retail = sp["retail"]
    oh, on = objof(wdh, a), objof(wdn, a)
    if not oh or not on: cg.append((a, "FAIL", "object missing")); dg.append((a, "FAIL", "object missing")); continue
    hl = old if a == next((x[3] for x in ren if x[0] == a), a) else sp["leaf"]
    ph, wh = pairs(oh, old or sp["leaf"], a, retail); pn, wn = pairs(on, new or sp["leaf"], a, retail)
    added = sorted(pn - ph)
    bad = [f"{s}->{t} (self {self_of(t)[:60]})" for s, t in added if s != self_of(t)]
    unchecked = [w for w in wn if w.startswith("RELOC_UNCHECKED")]
    v = "FAIL" if bad or unchecked else "PASS"
    cg.append((a, v, f"pairs HEAD {len(ph)} new {len(pn)} added {len(added)}; " + ("; ".join(bad) if bad else "") + ("; ".join(unchecked))))
    cnt["callee_" + v] += 1
    dh, dn = defs(oh), defs(on)
    # expected: every HEAD definer of the moved class respelled with the added scope (old self's class C -> new spelling's scopes)
    mo = re.match(r"^\?\w+@(\w+)@@", old); mn = re.match(r"^\?\w+@(\w+)@((?:\w+@)+)@", new)
    exp = set(dh)
    if mo and mn and mo.group(1) == mn.group(1):
        C, scm = mo.group(1), mn.group(2)
        exp = {re.sub(r"^(\?\?_[7GE])" + C + r"@@", r"\g<1>" + C + "@" + scm + "@", x) for x in dh}
    dv = "PASS" if dn == exp else "FAIL"
    ctl = "FLAGS" if (dn | {"??_7CPlanted@@6B@"}) != exp else "MISSED"
    dg.append((a, dv, f"HEAD {sorted(dh)} new {sorted(dn)} expected {sorted(exp)}; planted control {ctl}"))
    cnt["definers_" + dv] += 1; cnt["control_" + ctl] += 1
(B / "evidence").mkdir(exist_ok=True)
(B / "evidence" / "CALLEE.tsv").write_text("address\tverdict\tdetail\n" + "".join("\t".join(x) + "\n" for x in cg))
(B / "evidence" / "DEFINERS.tsv").write_text("address\tverdict\tdetail\n" + "".join("\t".join(x) + "\n" for x in dg))
print(dict(cnt))
