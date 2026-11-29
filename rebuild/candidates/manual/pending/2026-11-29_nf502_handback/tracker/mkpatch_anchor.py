#!/usr/bin/env python3
"""mkpatch_anchor.py <in naming_status.py> <out.py>: the R501-4b initializer-anchor rule (NF502) inserted into a tracker copy."""
import sys
t = open(sys.argv[1], encoding="utf-8").read()
a = '''        def _agrees(d, s=None):
            r = rec.get(d, {})'''
b = '''        # NF502 (R498-2 / R501-4b): the initializer anchor (rebuild/oracles/einit_anchors.tsv `row  kind  egor_object  X  fablewin_object
        # datum_symbol  row_sha1  basis`). A row whose datums are all file-static (VC7.1 C-style `_X`, storage class 3 in its own object,
        # never in the PDB name sets) has no datum line here; it closes when its line's object order placed it on the PDB proc
        # `dynamic initializer for 'X'` (tools anchor502.py: object, size and order in Ego_r, and FableWin), the tracker finds that proc
        # in that object, and in no other object, in BOTH PDB object lists (one name, one place), the line's datum symbol is `_X`, and the row's text hash still matches.
        anch = {}
        _ap = P("rebuild", "oracles", "einit_anchors.tsv")
        if os.path.exists(_ap):
            import hashlib
            _procs = {}
            for _k, _fn in (("egor", "egor_obj_functions.tsv"), ("fablewin", "fablewin_obj_functions.tsv")):
                _s = collections.defaultdict(set)
                for _l in open(P("ghidra_out", _fn), encoding="utf-8", errors="replace"):
                    _q = _l.rstrip("\\n").split("\\t")
                    if len(_q) > 5 and "dynamic initializer for '" in _q[5]: _s[_q[5].split("dynamic initializer for '", 1)[1][:-2]].add(_q[0])
                _procs[_k] = _s
            for _l in open(_ap, encoding="utf-8").read().splitlines()[1:]:
                _x = _l.split("\\t")
                if len(_x) < 7 or _x[1].strip() != "I": continue
                _r = _x[0].strip().lower().replace("0x", "").zfill(8)
                try:
                    with open(P("rebuild", "src", "compiled", ent[_r]["Source"]), "rb") as _f: _hh = hashlib.sha1(_f.read()).hexdigest()
                except (KeyError, OSError):
                    continue
                _o, _X, _fo, _ds = _x[2], _x[3], _x[4], _x[5].strip()
                if (_hh == _x[6].strip() and _ds == "_" + _X and _procs["egor"].get(_X) == {_o} and _procs["fablewin"].get(_X) == {_fo}
                        and _o.replace("\\\\", "/").split("/")[-1].lower() == _fo.replace("\\\\", "/").split("/")[-1].lower()):
                    anch[_r] = _X
''' + a
assert t.count(a) == 1; t = t.replace(a, b)
c = '''                ds = datums.get(t2, set())
                if ds and all(rec.get(d, {}).get("status") == "agree_pdb" for d in ds):'''
d = '''                ds = datums.get(t2, set())
                if not ds and t2 in anch:
                    e_done.add(t2); rec[t2].update(status="agree_std", tier="", fix=""); status[t2] = "agree_std"; continue
''' + c
assert t.count(c) == 1; t = t.replace(c, d)
open(sys.argv[2], "w", encoding="utf-8").write(t)
