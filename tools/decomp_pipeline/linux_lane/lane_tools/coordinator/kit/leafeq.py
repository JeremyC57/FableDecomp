#!/usr/bin/env python3
"""leafeq.py <head.obj> <new.obj> <head_leaf> <new_leaf> [RENAME.tsv] : the graded function's COMDAT only (naming kits n02+, for ports
whose class model changes, so the whole-object objeq_rename does not apply): the section defining <head_leaf> in HEAD and the one
defining <new_leaf> in the new object have equal size, characteristics and raw bytes, and equal relocations (offset, type, target name
after the map; the leaf pair itself is mapped). PASS / FAIL on the last line.
(tools02f, S2_SUBDEF-2) Anonymous-namespace hashes are normalised everywhere (objeq_rename.N: only the 8 hex digits after `?A0x`), in the
leaf names, the map and the relocation targets: the hash follows the tree root path, so a pinned name fails at the landing tree. The
`?A0x` token itself stays, so a leaf that moves into or out of an anonymous namespace still fails.
(P4B_TOOLS_AL, ruling R1c) `--retail-addr HEX` (optional, first argument): an alignment-only difference is accepted, measured and
improvement-only: size, raw bytes and relocations under the map equal, every characteristic bit equal except IMAGE_SCN_ALIGN
(0x00F00000), and the retail address is a multiple of the new alignment and not of HEAD's. The verdict line `LEAFEQ_R1C ALIGN_ACCEPT ...`
is printed before PASS; any other alignment difference stays a FAIL with its reason. The gate (step 7d) also checks the row's step-4
grade against HEAD's. Without the flag the check is unchanged."""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))   # coordinator/objeq_rename.py (shared kit tools)
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))   # a kit's own tools/ copy
from objeq_rename import coff, N
retail = None
if len(sys.argv) > 2 and sys.argv[1] == '--retail-addr': retail = int(sys.argv[2], 16); del sys.argv[1:3]
h, n, hl, nl = sys.argv[1:5]
hl, nl = N(hl), N(nl)
mp = {hl: nl}
if len(sys.argv) > 5:
    for l in open(sys.argv[5]).read().splitlines():
        q = l.split('\t')
        if len(q) > 1 and q[0] != 'old': mp[N(q[0])] = N(q[1])
def leafsec(path, leaf):
    secs, syms = coff(path)
    d = [s for s in syms.values() if N(s['name']) == leaf and s['sec'] > 0]
    assert len(d) == 1, (path, leaf, len(d))
    s = secs[d[0]['sec'] - 1]
    rel = [(o, t, N(syms[i]['name'])) for o, i, t in s['rel']]
    return s, rel
hs, hr = leafsec(h, hl); ns, nr = leafsec(n, nl)
bad = []
ALIGN = 0x00F00000
def align(ch):
    c = (ch & ALIGN) >> 20
    return 1 << (c - 1) if c else 16          # 0: no alignment flag in the object (the linker default, 16 bytes)
hr2 = [(o, t, mp.get(x, x)) for o, t, x in hr]
relok = hr2 == nr
accept = None
if (hs['size'], hs['raw']) == (ns['size'], ns['raw']) and hs['ch'] != ns['ch'] and (hs['ch'] & ~ALIGN) == (ns['ch'] & ~ALIGN):
    ha, na = align(hs['ch']), align(ns['ch'])
    why = f'head align {ha}, new align {na}'
    if retail is None: bad.append(f'section alignment differs only ({why}); no --retail-addr given')
    elif not relok: bad.append(f'section alignment differs ({why}) and the relocations differ too')
    elif retail % na == 0 and retail % ha != 0: accept = f'LEAFEQ_R1C ALIGN_ACCEPT {why}: retail 0x{retail:08X} mod {na} = 0, mod {ha} = {retail % ha}'
    else: bad.append(f'section alignment differs only ({why}) but is not an improvement: retail 0x{retail:08X} mod {na} = {retail % na}, mod {ha} = {retail % ha}')
elif (hs['size'], hs['ch'], hs['raw']) != (ns['size'], ns['ch'], ns['raw']): bad.append('section size / characteristics / bytes differ')
if not relok: bad.append('relocations differ: %s' % [(a, b) for a, b in zip(hr2, nr) if a != b][:4])
if accept and not bad: print(accept)
for b in bad: print(b)
print('LEAFEQ', 'FAIL' if bad else 'PASS', f'({hs["size"]} bytes, {len(hr)} relocations, map {len(mp)} lines)')
sys.exit(1 if bad else 0)
