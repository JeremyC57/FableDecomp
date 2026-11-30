#!/usr/bin/env python3
# rgate517.py (NF517): rgate507 with RG_TABLE=<a sandbox reloc_bindings.tsv> (the batch TABLE_CHANGES applied) in place of the repo table.
"""rgate507.py (NF507): rgate504 + a target respelled in the batch (selfren.tsv) is checked against its new self. rgate504.py <batch> <wd_head> <wd_new> <rec.json> [--leaf-from self|row]: NF504 relocation gates per row, from the vland objects (no compile).
  callee   reloc_identity.check on the row's graded leaf, HEAD and new (addend subtracted: data at sym+4 resolves to the base).
           differential: every (symbol, target) pair new has that HEAD lacks must be the target's tracker self (agree_pdb: its PDB spelling);
           absolute: every pair of the new object, classified SELF (equals the target's self / PDB spelling), DEBT (another spelling, also at
           HEAD), NEW_BAD (another spelling, not at HEAD).
  table    the reloc_bindings.tsv lines this row witnesses, re-derived from the NEW object: REPRODUCED / GONE (-> a TABLE_CHANGES delete or
           respell); a new pair that no table line holds -> `add` when (symbol, target) has no line, else `sidecar` (R501-1: a second
           witness of an existing pair goes to datum_witnesses.tsv for a datum, or is left to the table's single witness for code).
  definers the `??_7` / `??_G` / `??_E` symbols the object defines, HEAD v new, with a planted `??_7CPlanted@@6B@` control.
The leaf is the row's `// Leaf:` symbol in each version (a self respell grades the new self in the new object).
Writes batches/<b>/evidence/RGATE.tsv, PAIRS_NEW.tsv, TABLE_DERIVED.tsv and prints counts."""
import sys, os, re, json, collections
from pathlib import Path
sys.path.insert(0, "/home/user/FableDecomp/tools/decomp_pipeline"); sys.dont_write_bytecode = True
import reloc_identity as RI, verify_and_land as V
W = Path(__file__).resolve().parent.parent; sys.path.insert(0, str(W / "tools")); import witness501 as WI
b, wdh, wdn, recp = sys.argv[1:5]; B = W / "batches" / b; rec = json.load(open(recp))
rows = (B / "rows.txt").read_text().split()
tab = [l.rstrip("\n").split("\t") for l in open(os.environ.get("RG_TABLE", "/home/user/FableDecomp/rebuild/oracles/reloc_bindings.tsv"), encoding="utf-8")][1:]
pairs_tab = collections.defaultdict(set)
for f in tab:
    if len(f) > 2: pairs_tab[(f[0], f[1].lower())].add(f[2].lower())
def objof(wd, a):
    p = Path(wd) / a[:2] / a[2:4] / a / (a + ".obj"); return p if p.exists() else None
def leaf_in(path):
    m = re.search(r"^// Leaf:\s*(\S+)", open(path, encoding="utf-8", errors="replace").read(), re.M); return m.group(1) if m else None
def leafbytes(obj, leaf, n):
    secs, syms = RI.coff_read(obj)
    for s in syms.values():
        if s["name"] == leaf and s["sec"] > 0: return secs[s["sec"] - 1]["data"][s["value"]:s["value"] + n]
    return None
def pairs(obj, leaf, a, retail):
    built = leafbytes(obj, leaf, len(retail))
    hard, warn, pr = RI.check(os.environ.get("RG_ROOT", "/home/user/FableDecomp"), V.OBJDUMP, obj, leaf, a, retail, built=built)
    return {(s, "%08x" % t) for o, k, s, t in pr}, hard, warn
def defs(obj):
    secs, syms = RI.coff_read(obj)
    return {s["name"] for s in syms.values() if s["sec"] > 0 and s["cls"] == 2 and s["name"][:4] in ("??_7", "??_G", "??_E")}
UNITSELF = {}   # NF507: a target whose self is respelled IN this batch (selfren.tsv) is compared against its NEW self (both PDB sets
                # carry it: lgen507 / access507 require that), since the tracker base record still holds the HEAD (old) self
if (B / "selfren.tsv").exists():
    for _l in (B / "selfren.tsv").read_text().splitlines():
        _f = _l.split("\t")
        if len(_f) > 2: UNITSELF[_f[0]] = _f[2]
def self_of(t):
    # the target's PDB spelling when the tracker has one (agree_pdb, or a split address whose PDB name is known), else its landed self
    if t in UNITSELF: return UNITSELF[t]
    r = rec.get(t, {}); return r.get("pdb_spelling") or (r.get("self_leaf") or "")
out, pn_all, td = [], [], []; cnt = collections.Counter()
for a in rows:
    sp = WI.row_spec(a); retail = sp["retail"]
    oh, on = objof(wdh, a), objof(wdn, a)
    if not oh or not on: out.append((a, "FAIL", "object missing", "", "", "")); continue
    lh = leaf_in(B / "orig" / "rows" / (a + ".cpp")) or sp["leaf"]; ln = leaf_in(B / "rows" / (a + ".cpp")) or sp["leaf"]
    ph, hh, wh = pairs(oh, lh, a, retail); pn, hn, wn = pairs(on, ln, a, retail)
    added = sorted(pn - ph)
    dbad = [f"{s}->{t}" for s, t in added if s != self_of(t)]
    ab = collections.Counter()
    for s, t in sorted(pn):
        k = "SELF" if s == self_of(t) else ("DEBT" if (s, t) in ph else "NEW_BAD"); ab[k] += 1
        pn_all.append((a, s, t, k, self_of(t)))
    dv = "PASS" if not dbad and not hn else "FAIL"
    av = "PASS" if not ab["NEW_BAD"] else "FAIL"
    # table lines this row witnesses, re-derived
    for f in tab:
        if len(f) > 2 and f[2].lower() == a:
            st = "REPRODUCED" if (f[0], f[1].lower()) in pn else "GONE"
            td.append((a, st, f[0], f[1].lower(), "")); cnt["table_" + st] += 1
    for s, t in sorted(pn):
        if a in pairs_tab.get((s, t), set()): continue
        k = "add" if not pairs_tab.get((s, t)) else "sidecar"
        td.append((a, k, s, t, ",".join(sorted(pairs_tab.get((s, t), set()))))); cnt["table_" + k] += 1
    dh, dn = defs(oh), defs(on)
    defv = "PASS" if dh == dn else "FAIL"; ctl = "FLAGS" if (dn | {"??_7CPlanted@@6B@"}) != dh else "MISSED"
    out.append((a, dv, av, defv + "/control " + ctl, f"pairs HEAD {len(ph)} new {len(pn)} added {len(added)} " + "; ".join(dbad), dict(ab).__repr__()))
    cnt["diff_" + dv] += 1; cnt["abs_" + av] += 1; cnt["definers_" + defv] += 1; cnt["control_" + ctl] += 1
(B / "evidence").mkdir(exist_ok=True)
(B / "evidence" / "RGATE.tsv").write_text("address\tcallee_differential\tcallee_absolute\tdefiners\tdetail\tabsolute_counts\n" + "".join("\t".join(map(str, x)) + "\n" for x in out))
(B / "evidence" / "PAIRS_NEW.tsv").write_text("address\tsymbol\ttarget\tclass\ttarget_self\n" + "".join("\t".join(x) + "\n" for x in pn_all))
(B / "evidence" / "TABLE_DERIVED.tsv").write_text("address\tverdict\tsymbol\ttarget\tother_witnesses\n" + "".join("\t".join(x) + "\n" for x in td))
print(b, dict(cnt))
