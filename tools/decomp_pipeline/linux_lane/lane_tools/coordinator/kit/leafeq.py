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
grade against HEAD's. Without the flag the check is unchanged.
(R1d, 2026-12-26) With `--retail-addr` a 16 -> 1 change at a multiple of 16 is accepted too when size_stretch.py says yes for the row: no filler byte before it, a
stretch of size-compiled functions on both sides of it in $FABLE_EXE, and a line in HEAD's rebuild/oracles/size_stretch.tsv with the PDBs' alignment. Verdict line
`LEAFEQ_R1D SIZE_STRETCH_ACCEPT ...`; the gate checks the grade as for R1c.
(R1e, owner 2026-12-28) With `--retail-addr` a 1 -> 16 change is accepted when size_stretch.py `pad` says yes for the row: it starts on a multiple of 16, only 0xCC stands between the end of the
function before it and its start (1 to 15 bytes) and behind it up to the next multiple of 16, and HEAD's rebuild/oracles/pad_align.tsv lists it with its symbol and these places. Verdict line
`LEAFEQ_R1E PAD_ACCEPT ...`; the gate checks the grade as for R1c.
(R-B2-1, 2026-12-20) `--data-addend PAIRS.tsv BINDINGS.tsv` (optional, before the positional arguments): a data relocation whose
target spelling changes AND whose addend changes is accepted when the pair (old spelling, new spelling) is listed in the kit's PAIRS.tsv,
both relocations are DIR32 / DIR32NB at the same offset, each spelling resolves to exactly one retail address in BINDINGS.tsv
(reloc_bindings.tsv), retail(old) + addend(old) == retail(new) + addend(new), and the bytes outside those 4-byte addend fields are equal.
Each accepted relocation prints a `LEAFEQ_DATA_ADDEND ...` line before PASS. Anything else stays a FAIL.
(B, 2026-12-22) A map line may carry a third column, the hex offset of one relocation: it holds for that relocation only and only between
two `__real@` constants, for a row where one wrong constant becomes two right ones. An offset where HEAD does not name the old constant is a FAIL.
The new spelling's PDB evidence and the RELOCATION_MATCH-before-and-after condition are checked by the gate and the README, not here.
(NE4, 2026-12-23) `--number-symbol KIT ROW FABLE_EXE BINDINGS` (optional, before the positional arguments): a retail address HEAD's function holds as a plain
number and the new one names as a symbol, one line per place in the kit's NUMBER_SYMBOL.tsv, each proven by number_symbol.py; prints LEAFEQ_NUMBER_SYMBOL lines.
`--class-table FILE` with it: vtgate2's output for the new object; only then may a line name a class table the object defines (number_symbol.py, 5b).
Never with --eh. Everything outside the accepted places is compared as without it.
(Owner, 2026-12-25) `--text-site KIT ROW FABLE_EXE HEAD_BINDINGS NEW_BINDINGS NAMES PDB_FOLDER` (optional, before the positional arguments): a place where
HEAD names a text constant and Fable.exe holds a named variable, one line per place in the kit's TEXT_SITE.tsv, each proven by text_site.py; prints
LEAFEQ_TEXT_SITE lines, on PASS only. One text for another stays a FAIL. Never with --eh.
(B and A, 2026-12-22) `--eh --funclet HEX` (first arguments, with no other option): for an EH funclet row whose parent function moves into a unit
(funclet_row.py says which rows). The leaf is the parent; leafeq_eh.py compares the leaf's section and every section tied to it."""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))   # coordinator/objeq_rename.py (shared kit tools)
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))   # a kit's own tools/ copy
from objeq_rename import coff, N
if '--eh' in sys.argv[1:]:
    import leafeq_eh; sys.exit(leafeq_eh.main(sys.argv[1:]))
retail = None
daddr = None
nsym = None; vtab = ''; tsite = None
while len(sys.argv) > 2 and sys.argv[1] in ('--retail-addr', '--data-addend', '--number-symbol', '--class-table', '--text-site'):
    if sys.argv[1] == '--retail-addr': retail = int(sys.argv[2], 16); del sys.argv[1:3]
    elif sys.argv[1] == '--number-symbol': nsym = sys.argv[2:6]; del sys.argv[1:6]
    elif sys.argv[1] == '--text-site': tsite = sys.argv[2:9]; del sys.argv[1:9]
    elif sys.argv[1] == '--class-table': vtab = sys.argv[2]; del sys.argv[1:3]
    else: daddr = (sys.argv[2], sys.argv[3]); del sys.argv[1:4]
h, n, hl, nl = sys.argv[1:5]
hl, nl = N(hl), N(nl)
mp = {hl: nl}; at = {}
if len(sys.argv) > 5:
    for l in open(sys.argv[5]).read().splitlines():
        q = l.split('\t')
        if len(q) > 1 and q[0] != 'old':
            if len(q) > 2 and q[2]:
                assert q[0].startswith('__real@') and q[1].startswith('__real@'), 'a per-offset map line is for __real@ constants only: ' + l
                at[int(q[2], 16)] = (q[0], q[1])
            else: mp[N(q[0])] = N(q[1])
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
hr2 = [(o, t, at[o][1] if o in at and at[o][0] == x else mp.get(x, x)) for o, t, x in hr]
unused = [o for o in at if not any(q == o and x == at[o][0] for q, _, x in hr)]
if unused: bad.append('per-offset map lines that name no relocation of HEAD: ' + ' '.join('+0x%x' % o for o in unused))
nused = []; tused = []
if tsite:
    import text_site
    tok, tused, tbad = text_site.accept(*tsite, coff(h), coff(n), hl, nl); bad += tbad
    hr2 = [(o, t, tok.get(o, x)) for o, t, x in hr2]
if nsym:
    import number_symbol
    nok, nused, nbad = number_symbol.accept(*nsym, coff(h), coff(n), hl, nl, vtab); bad += nbad
    hraw_, (hr, hr2) = number_symbol.apply(nok, hs['raw'], (hr, hr2)); hs = dict(hs, raw=hraw_)
relok = hr2 == nr
dacc = []
if not relok and daddr and len(hr) == len(nr) and hs['size'] == ns['size'] and hs['ch'] == ns['ch']:
    pairs = set()
    for l in open(daddr[0]).read().splitlines():
        q = l.split('\t')
        if len(q) > 1 and not l.startswith('#') and q[0] != 'old': pairs.add((N(q[0]), N(q[1])))
    tgt = {}
    for l in open(daddr[1]).read().splitlines()[1:]:
        q = l.split('\t')
        if len(q) > 1: tgt.setdefault(N(q[0]), set()).add(int(q[1], 16))
    hraw, nraw = bytearray(hs['raw']), bytearray(ns['raw'])
    ok = True
    for (ho, ht, hx), (no, nt, nx), (_, _, hxm) in zip(hr, nr, hr2):
        if (ho, ht, hxm) == (no, nt, nx): continue
        if ho != no or ht != nt or ht not in (6, 7) or (hx, nx) not in pairs: ok = False; break
        a, b = tgt.get(hx, set()), tgt.get(nx, set())
        if len(a) != 1 or len(b) != 1: ok = False; break
        ha_ = int.from_bytes(hraw[ho:ho + 4], 'little', signed=True); na_ = int.from_bytes(nraw[no:no + 4], 'little', signed=True)
        ra, rb = next(iter(a)), next(iter(b))
        if ra + ha_ != rb + na_: ok = False; break
        dacc.append(f'LEAFEQ_DATA_ADDEND +0x{ho:x} {hx} 0x{ra:08X}+{ha_} == {nx} 0x{rb:08X}+{na_} = 0x{ra + ha_:08X}')
        hraw[ho:ho + 4] = b'\0\0\0\0'; nraw[no:no + 4] = b'\0\0\0\0'
    if ok and dacc and bytes(hraw) == bytes(nraw):
        relok = True; hs = dict(hs, raw=bytes(nraw)); ns = dict(ns, raw=bytes(nraw))
    else: dacc = []
accept = None
if (hs['size'], hs['raw']) == (ns['size'], ns['raw']) and hs['ch'] != ns['ch'] and (hs['ch'] & ~ALIGN) == (ns['ch'] & ~ALIGN):
    ha, na = align(hs['ch']), align(ns['ch'])
    why = f'head align {ha}, new align {na}'
    if retail is None: bad.append(f'section alignment differs only ({why}); no --retail-addr given')
    elif not relok: bad.append(f'section alignment differs ({why}) and the relocations differ too')
    elif retail % na == 0 and retail % ha != 0: accept = f'LEAFEQ_R1C ALIGN_ACCEPT {why}: retail 0x{retail:08X} mod {na} = 0, mod {ha} = {retail % ha}'
    elif (ha, na) == (16, 1):
        import size_stretch; k, t = size_stretch.at_head(retail, nl)
        if k: accept = f'LEAFEQ_R1D SIZE_STRETCH_ACCEPT {why}: retail 0x{retail:08X} mod 16 = 0 by chance: {t}'
        else: bad.append(f'section alignment differs only ({why}) but is not an improvement: retail 0x{retail:08X} mod 16 = 0; {t}')
    elif (ha, na) == (1, 16):
        import size_stretch; k, t = size_stretch.pad_at_head(retail, nl, ns['size'])
        if k: accept = f'LEAFEQ_R1E PAD_ACCEPT {why}: {t}'
        else: bad.append(f'section alignment differs only ({why}) but Fable.exe does not prove it: {t}')
    else: bad.append(f'section alignment differs only ({why}) but is not an improvement: retail 0x{retail:08X} mod {na} = {retail % na}, mod {ha} = {retail % ha}')
elif (hs['size'], hs['ch'], hs['raw']) != (ns['size'], ns['ch'], ns['raw']): bad.append('section size / characteristics / bytes differ')
if not relok: bad.append('relocations differ: %s' % [(a, b) for a, b in zip(hr2, nr) if a != b][:4])
for u in nused: print(u)
if accept and not bad: print(accept)
if not bad:
    for d in dacc + tused: print(d)
for b in bad: print(b)
print('LEAFEQ', 'FAIL' if bad else 'PASS', f'({hs["size"]} bytes, {len(hr)} relocations, map {len(mp) + len(at)} lines)')
sys.exit(1 if bad else 0)
