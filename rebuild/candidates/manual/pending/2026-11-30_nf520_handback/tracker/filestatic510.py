#!/usr/bin/env python3
"""filestatic510.py <in tracker.py> <out tracker.py>: the R506-2 / R509-1 admitted-list rule for one-name-at-two-addresses file statics, as a
text patch of naming_status.py (the same edit as tools/PATCHES/naming_status_file_statics.patch). rebuild/oracles/file_statics.tsv
(`target  symbol  row  row_sha1  note`): a (symbol, target) pair is a file-static (TU-local, storage class 3) definition, so it is not a
second address of an external name. A line is admitted only when its row is the catalog row at the target, the tracker self there is
the symbol, and naming_status.row_sha1 of the row equals the line's hash (the hash covers the owner TU a thin row includes, R503-6); an
admitted pair is left out of the shared-name count. A line whose hash does not match is ignored (the pair counts as before)."""
import sys
src, dst = sys.argv[1:3]; s = open(src, encoding="utf-8").read()
old = """    single = collections.defaultdict(list)
    for t2, r2 in rec.items():
        if r2["status"] in ("agree_unverified", "agree_std", "agree_pdb") and r2["n_spellings"] == 1:
            s2 = r2["self_leaf"] or r2["pdb_spelling"] or r2["spellings"].split(" (")[0]
            if _not_a_second_address(t2, s2): continue
            single[s2].append(t2)
"""
new = """    # NF510 (R506-2 / R509-1): an admitted file static (rebuild/oracles/file_statics.tsv: target, symbol, row, row_sha1, note) is a TU-local
    # definition, not a second address of an external name: it is left out of the shared-name count when its row hash still matches.
    _fs = set(); _fsp = P("rebuild", "oracles", "file_statics.tsv")
    if os.path.exists(_fsp):
        for _l in open(_fsp, encoding="utf-8").read().splitlines()[1:]:
            _x = _l.split("\\t")
            if len(_x) < 4: continue
            _t, _s, _r = _x[0].strip().lower().replace("0x", "").zfill(8), _x[1].strip(), _x[2].strip().lower().replace("0x", "").zfill(8)
            if _t != _r or _r not in ent or rec.get(_t, {}).get("self_leaf") != _s: continue
            if row_sha1(ent[_r]["Source"]) == _x[3].strip(): _fs.add((_s, _t))
    single = collections.defaultdict(list)
    for t2, r2 in rec.items():
        if r2["status"] in ("agree_unverified", "agree_std", "agree_pdb") and r2["n_spellings"] == 1:
            s2 = r2["self_leaf"] or r2["pdb_spelling"] or r2["spellings"].split(" (")[0]
            if _not_a_second_address(t2, s2): continue
            if (s2, t2) in _fs: continue
            single[s2].append(t2)
"""
assert s.count(old) == 1, "anchor"
open(dst, "w", encoding="utf-8").write(s.replace(old, new)); print("patched")
