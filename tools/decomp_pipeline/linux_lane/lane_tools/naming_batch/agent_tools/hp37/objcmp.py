#!/usr/bin/env python3
"""objcmp.py <head.obj> <new.obj> <leaf>: HEAD v new object of one row. Prints: graded symbol each side, leaf bytes equal (raw / reloc
masked), external symbols defined (with COMDAT kind) and undefined that differ between the two, and every code function whose bytes differ.
No bytes are printed. Run with python3 -I -B, lane env sourced (imports pk_all / verify_and_land read-only)."""
import sys, os, contextlib, io
sys.path.insert(0, "/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/pk_all")  # HP37: repo pk_all
import pk_all as K
V = K.V
h, n, leaf = sys.argv[1:4]
LEAVES = dict(zip((h, n), leaf.split('|') if '|' in leaf else (leaf, leaf)))   # HP31: 'headleaf|newleaf'
def info(p):
    leaf = LEAVES[p]
    with contextlib.redirect_stderr(io.StringIO()):
        b, sec, g = V.obj_text(p, leaf)
    syms, secs, raw, relocs = K.coff(p)
    d, u = {}, set()
    for s in syms.values():
        if s['cls'] != 2: continue
        if s['sec'] == 0: u.add(s['name'])
        elif s['sec'] > 0: d[s['name']] = K.kind_of(secs, s['sec'], 2) + ('/code' if secs[s['sec']]['flags'] & K.IMAGE_SCN_CNT_CODE else '/data')
    fns = K.functions(syms, secs); body = {}
    for f, (sc, a0, a1, cls) in fns.items():
        rels = [o - a0 for o, _, _ in relocs(sc) if a0 <= o < a1]
        body[f] = V.mask(raw(sc)[a0:a1], rels)
    return b, g, d, u, body, V.obj_relocs(p, sec)
bh, gh, dh, uh, fh, rh = info(h); bn, gn, dn, un, fn, rn = info(n)
print('graded', gh == gn, gh if gh == gn else f'{gh} -> {gn}')
print('leaf_raw_equal', bh == bn, 'leaf_masked_equal', V.mask(bh, rh) == V.mask(bn, rn), len(bh), len(bn))
for s in sorted(set(dh) | set(dn)):
    if dh.get(s) != dn.get(s): print('DEF', s, dh.get(s, '-'), '->', dn.get(s, '-'))
for s in sorted(uh ^ un): print('UND', s, 'head' if s in uh else '-', 'new' if s in un else '-')
for f in sorted(set(fh) & set(fn)):
    if fh[f] != fn[f]: print('BODY_DIFF', f, len(fh[f]), len(fn[f]))
