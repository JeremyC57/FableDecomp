#!/usr/bin/env python3
"""triage382.py FL OUT.tsv : the strong-only LNK2005 symbols that 2+ landed rows have as their own leaf (STRONG_ONLY_CAUSES.tsv
'two homes'). Per symbol: name class (decorated external / compiler-local / C), the homes with their manifest module and address range,
the binders per home (current census cache), each home's tracker status (naming census), whether the object copies are identical, and
for identical copies whether the RETAIL relocation targets agree (each home's own object gives the relocation offsets; the retail bytes
at the home address give the target: rel32 resolved, dir32 read). Differing retail targets = distinct functions under one label."""
import sys, os, re, struct, collections
FL, outp = sys.argv[1:3]; S = os.environ['S']; W = os.environ['W']
sys.path.insert(0, W + '/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as CP
exe = open(os.environ['FABLE_EXE'], 'rb').read()
pe = struct.unpack_from('<I', exe, 0x3c)[0]; ns = struct.unpack_from('<H', exe, pe + 6)[0]; opt = struct.unpack_from('<H', exe, pe + 20)[0]
secs = [struct.unpack_from('<8sIIII', exe, pe + 24 + opt + 40 * i) for i in range(ns)]
def rb(va, n):
    rva = va - 0x400000
    for nm, vs, vaddr, rs, rp in secs:
        if vaddr <= rva < vaddr + vs: return exe[rp + rva - vaddr: rp + rva - vaddr + n]
    return b''
def objsec(path, sym):
    d = open(path, 'rb').read(); _, nsec, _, symp, nsym, op, _ = struct.unpack_from('<HHIIIHH', d, 0); strt = symp + nsym * 18
    def nm(o):
        r = d[o:o + 8]
        if r[:4] == b'\0\0\0\0':
            off = struct.unpack_from('<I', r, 4)[0]; e = d.index(b'\0', strt + off); return d[strt + off:e].decode('latin1')
        return r.rstrip(b'\0').decode('latin1')
    sc = [struct.unpack_from('<8sIIIIIIHHI', d, 20 + op + k * 40) for k in range(nsec)]; names = {}; tgt = None; i = 0
    while i < nsym:
        o = symp + i * 18; n = nm(o); val, sec, typ, cls, naux = struct.unpack_from('<IhHBB', d, o + 8); names[i] = n
        if n == sym and cls == 2 and sec > 0: tgt = (sec, val)
        i += 1 + naux
    if not tgt: return None
    s = sc[tgt[0] - 1]; size, preloc, nrel = s[3], s[5], s[7]; rel = []
    for j in range(nrel):
        va, si, ty = struct.unpack_from('<IIH', d, preloc + 10 * j); rel.append((va - tgt[1], ty, names.get(si, '?')))
    return size - tgt[1], rel
def retail_targets(addr, rel):
    a = int(addr, 16); b = rb(a, max([o for o, _, _ in rel] + [0]) + 8); out = []
    for o, ty, n in rel:
        if o < 0 or o + 4 > len(b): out.append('?'); continue
        v = struct.unpack_from('<i', b, o)[0]
        out.append('%08x' % ((a + o + 4 + v) & 0xffffffff) if ty == 0x14 else '%08x' % (v & 0xffffffff))
    return out
man = {}
for l in open('/home/user/FableDecomp/rebuild/manifest/functions.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]:
    q = l.split('\t'); man[q[0].lower()] = (q[1], q[2])
trk = {}
for l in open('/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-12-15_naming_census/NAMING_WORK.tsv').read().splitlines()[1:]:
    q = l.split('\t'); trk[q[0].lower()] = q[2]
P, miss = CP.pairs(W, S + '/census/cache'); B = CP.binders(P)
def rng(a):
    x = int(a, 16)
    return 'audio/codec lib (0x00C09xxx-0x00C9Fxxx)' if 0x00c09000 <= x < 0x00ca0000 else 'DirectShow/video lib (0x00CA-0x00CB)' if 0x00ca0000 <= x < 0x00cb0000 else 'script / quest (0x00CB-0x00F3)' if 0x00cb0000 <= x < 0x00f40000 else 'engine/game (< 0x00C09000)' if x < 0x00c09000 else 'other'
rows = []; C = collections.Counter()
for l in open(FL + '/STRONG_ONLY_CAUSES.tsv').read().splitlines()[1:]:
    q = l.split('\t')
    if 'two homes' not in q[1]: continue
    sym = q[0]; homes = [x.split(':')[0] for x in q[4].split() if ':H' in x]
    if not sym.startswith('?'): ncls = 'C symbol'
    elif re.search(r'\?A0x|^\?\?__E|^\?\?__F|\$S\d|_\$E|funclet|ehhandler|`', sym): ncls = 'compiler-local'
    else: ncls = 'decorated external'
    ident = 'identical' in q[1]; verdict = ''
    if ident:
        tl = set()
        for h in homes:
            r = objsec(FL + '/obj/%s.obj' % h, sym)
            if r: tl.add(tuple(retail_targets(h, r[1])))
        verdict = 'retail targets agree (one body at several addresses: ICF-style duplicates)' if len(tl) == 1 else 'retail targets differ (distinct functions under one label)' if tl else 'no object'
    else: verdict = 'object bytes differ (distinct functions)'
    binds = []
    for h in homes:
        bs = sorted(o for (s, t), os_ in B.items() if t == h for o in os_ if o != h) if False else None
    bind = {h: sorted({o for (s, t), os_ in B.items() if t == h and s == sym for o in os_ if o != h}) for h in homes}
    other = {h: sorted({s for (s, t), os_ in B.items() if t == h and s != sym}) for h in homes}
    ranges = sorted({rng(h) for h in homes}); mods = sorted({man.get(h, ('-', '-'))[1] for h in homes})
    tr = ' '.join('%s:%s' % (h, trk.get(h, '-')) for h in homes)
    on = 'OnCreate (N2 S2_SPLIT26S, hold)' if sym.startswith('?OnCreate@') else ''
    C[(ncls, verdict.split(' (')[0])] += 1
    rows.append('\t'.join([sym, ncls, verdict, ';'.join(ranges), ';'.join(mods)[:120], tr,
                           ' | '.join('%s<-%d same-name binders, other spellings: %s' % (h, len(bind[h]), ','.join(x[:50] for x in other[h][:2])) for h in homes)[:600], on]))
open(outp, 'w').write('symbol\tname_class\tverdict\taddress_ranges\tmanifest_modules\ttracker_status\tbinders\tnote\n' + '\n'.join(rows) + '\n')
for k, v in sorted(C.items()): print(v, k)
