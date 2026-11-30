#!/usr/bin/env python3
"""anchor_thunk504.py <in naming_status.py> <out.py>: NF504 item 4 tracker rule (R502-5 chain, R502-7, R501-4), applied as one text edit.

Rule: an atexit-thunk self `_$E<n>` whose datum is FILE-STATIC (no PDB spelling exists to wait for, so R498-2's "every datum agree_pdb"
can never hold) closes through its owner's anchor line, when ALL of these hold:
  - the thunk row is an Option S thin row of its initializer r: its text #includes r's ../src/compiled/ file (R502-7: the thunk is the
    compiler's `_$E2` from r's one definition; a stand-in thunk self is never done because its self is not `_$E<n>`);
  - r is anchored: r passed the einit_anchors.tsv admission this run (`anch`: hash, object, `_X`, one proc in both PDB object lists);
  - einit_thunks.tsv has the line (r, thunk) and its row_sha1 equals r's row_sha1 now (the chain re-derivation: r's `_$E1` registers it);
  - the thunk binds no datum of its own in the table or the sidecar (a PDB-named datum closes by R498-2 / R501-1 instead).
A thunk whose owner is not anchored stays open (planted control in tracker/compare)."""
import sys
src = open(sys.argv[1], encoding="utf-8").read()
anchor_end = "                    anch[_r] = _X\n"
assert src.count(anchor_end) == 1
block = anchor_end + '''        # NF504 (item 4): the thunks of anchored file-static initializers. thunk -> owner, from einit_thunks.tsv lines whose owner is anchored,
        # whose hash matches the owner now, and whose thunk row is an Option S thin row of that owner (it #includes the owner's file).
        anch_th = {}
        _cp4 = P("rebuild", "oracles", "einit_thunks.tsv")
        if anch and os.path.exists(_cp4):
            for _l in open(_cp4, encoding="utf-8").read().splitlines()[1:]:
                _x = _l.split("\\t")
                if len(_x) < 3: continue
                _r4 = _x[0].strip().lower().replace("0x", "").zfill(8); _t4 = _x[1].strip().lower().replace("0x", "").zfill(8)
                if _r4 not in anch or _r4 not in ent or _t4 not in ent: continue
                if row_sha1(ent[_r4]["Source"]) != _x[2].strip(): continue
                try:
                    _tt = open(P("rebuild", "src", "compiled", ent[_t4]["Source"]), encoding="utf-8", errors="replace").read()
                except OSError:
                    continue
                if ent[_r4]["Source"] in _COMPILED_INC.findall(re.sub(r"//[^\\n]*", "", _tt)): anch_th[_t4] = _r4
'''
src = src.replace(anchor_end, block, 1)
old = '''                if not ds and t2 in anch:   # R502-4: the anchor list's admission check certified one file-static datum, X (anchor_witness.py)
                    e_done.add(t2); rec[t2].update(status="agree_std", tier="", fix=""); status[t2] = "agree_std"; continue
'''
assert src.count(old) == 1
new = old + '''                if not ds and t2 in anch_th:   # NF504: the thunk of an anchored file-static initializer (Option S thin row, chain line re-derived)
                    e_done.add(t2); rec[t2].update(status="agree_std", tier="", fix=""); status[t2] = "agree_std"; continue
'''
src = src.replace(old, new, 1)
open(sys.argv[2], "w", encoding="utf-8").write(src)
print("patched", sys.argv[2])
