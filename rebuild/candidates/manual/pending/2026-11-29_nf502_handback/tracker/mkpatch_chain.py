#!/usr/bin/env python3
"""mkpatch_chain.py <in naming_status.py (anchor-patched)> <out.py>: the R501-2 chain rule (NF502) on top of the anchor rule.
rebuild/oracles/einit_thunks.tsv `row  thunk  row_sha1  note`: an `_$E1` whose compiled leaf only registers its atexit thunk
(`push offset _$E2 ; call _atexit`, reloc_identity) closes when that thunk is done itself (agree_std / agree_pdb: R498-2 on the thunk,
i.e. its datum is agree_pdb) and the row's text hash matches. Applied after the thunks' own verdicts (a second pass), so a chain never
closes on a thunk that is still open."""
import sys
t = open(sys.argv[1], encoding="utf-8").read()
a = '''    shared_pdb = []
    for s2, ts in single.items():'''
b = '''    # NF502 (R501-2): the chain rule, initializer -> its atexit thunk -> the thunk's datum (rebuild/oracles/einit_thunks.tsv)
    _cp = P("rebuild", "oracles", "einit_thunks.tsv")
    if "2" in R498 and os.path.exists(_cp):
        import hashlib
        _e_selves = {t2 for s2, ts in single.items() if _E_THUNK.match(s2) for t2 in ts}
        for _l in open(_cp, encoding="utf-8").read().splitlines()[1:]:
            _x = _l.split("\\t")
            if len(_x) < 3: continue
            _r = _x[0].strip().lower().replace("0x", "").zfill(8); _th = _x[1].strip().lower().replace("0x", "").zfill(8)
            if _r not in _e_selves or _r in e_done or datums.get(_r): continue
            try:
                with open(P("rebuild", "src", "compiled", ent[_r]["Source"]), "rb") as _f: _hh = hashlib.sha1(_f.read()).hexdigest()
            except (KeyError, OSError):
                continue
            if _hh == _x[2].strip() and rec.get(_th, {}).get("status") in ("agree_std", "agree_pdb"):
                e_done.add(_r); rec[_r].update(status="agree_std", tier="", fix=""); status[_r] = "agree_std"
''' + a
assert t.count(a) == 1; t = t.replace(a, b)
open(sys.argv[2], "w", encoding="utf-8").write(t)
