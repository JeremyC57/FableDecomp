#!/usr/bin/env python3
"""scan2.py FL : one pass over $FL/obj for the census follow-ons. For every symbol of PICKANY_DIFF.tsv / PICKANY_DIFF.strong.tsv and every
landed row's own leaf (t69 self_symbols graded line, else its // Leaf), each definer's (selection, size, hash of bytes + relocation names,
and the same hash with the symbol's own name and compiler-local $L / $SG / ?A0x tokens neutralised, and h_target: the relocation names
mapped to their retail address where reloc_bindings binds the name at exactly one address). Writes $FL/scan2.tsv:
object symbol role(sym/leaf/both) selection size h_full h_self."""
import sys, os, re, struct, hashlib
FL = sys.argv[1]; T = FL + '/t69'
AN = re.compile(r'\?A0x[0-9a-f]{8}'); LOC = re.compile(r'^(\$L|\$SG|\$T)\d+$'); COMDAT = 0x1000
want = set()
for f in ('PICKANY_DIFF.tsv', 'PICKANY_DIFF.strong.tsv'):
    for l in open(FL + '/' + f).read().splitlines()[1:]: want.add(l.split('\t')[0])
tgt = {}
for l in open(T + '/rebuild/oracles/reloc_bindings.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]:
    q = l.split('\t')
    if len(q) > 1: tgt.setdefault(AN.sub('?A0x', q[0]), set()).add(q[1])
TG = {k: next(iter(v)) for k, v in tgt.items() if len(v) == 1}   # a name bound at exactly one retail address
leaf = {}
for l in open(T + '/rebuild/oracles/self_symbols.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]:
    q = l.split('\t')
    if len(q) > 2 and q[1] and q[2] in ('MATCH', 'RELOCATION_MATCH'): leaf.setdefault(q[0].lower(), q[1])
ps = open(T + '/rebuild/build_candidates.ps1', encoding='utf-8-sig').read()
for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", b)); a = kv.get('Address', '').lower()
    if not a or a in leaf: continue
    try: t = open(T + '/rebuild/src/compiled/' + kv.get('Source', '-'), encoding='utf-8', errors='replace').read(8000)
    except OSError: continue
    m = re.search(r'^// Leaf:\s*(\S+)', t, re.M)
    if m: leaf[a] = m.group(1)
def read(path, keep):
    d = open(path, 'rb').read()
    _, nsec, _, symp, nsym, opt, _ = struct.unpack_from('<HHIIIHH', d, 0); strt = symp + nsym * 18
    def nm(o):
        r = d[o:o + 8]
        if r[:4] == b'\0\0\0\0':
            off = struct.unpack_from('<I', r, 4)[0]; e = d.index(b'\0', strt + off); return d[strt + off:e].decode('latin1')
        return r.rstrip(b'\0').decode('latin1')
    secs = [struct.unpack_from('<8sIIIIIIHHI', d, 20 + opt + k * 40) for k in range(nsec)]
    names = {}; sel = {}; defs = []; i = 0
    while i < nsym:
        o = symp + i * 18; n = nm(o); val, sec, typ, cls, naux = struct.unpack_from('<IhHBB', d, o + 8); names[i] = n
        if cls == 3 and naux == 1 and val == 0 and sec > 0: sel.setdefault(sec, d[o + 18 + 14])
        if cls == 2 and sec > 0 and n in keep: defs.append((n, sec, val))
        i += 1 + naux
    out = []
    for n, sec, val in defs:
        s = secs[sec - 1]; ch = s[9]; size, rptr, preloc, nrel = s[3], s[4], s[5], s[7]
        comdat = bool(ch & COMDAT); se = sel.get(sec, 0) if comdat else 0
        raw = d[rptr:rptr + size] if rptr else b''
        rel = []
        for j in range(nrel):
            va, si, ty = struct.unpack_from('<IIH', d, preloc + 10 * j); rel.append((va, ty, AN.sub('?A0x', names.get(si, '?'))))
        hf = hashlib.sha1(repr((size, raw, rel, val)).encode('latin1', 'replace')).hexdigest()[:12]
        rs = [(va, ty, '#SELF' if x == n else LOC.sub(r'\1#', x)) for va, ty, x in rel]
        hs = hashlib.sha1(repr((size, raw, rs, val)).encode('latin1', 'replace')).hexdigest()[:12]
        rt = [(va, ty, '#SELF' if x == n else ('@' + TG[x] if x in TG else LOC.sub(r'\1#', x))) for va, ty, x in rel]
        ht = hashlib.sha1(repr((size, raw, rt, val)).encode('latin1', 'replace')).hexdigest()[:12]
        out.append((n, se if comdat else 'plain', size, hf, hs, ht))
    return out
files = sorted(f for f in os.listdir(FL + '/obj') if f.endswith('.obj'))
with open(FL + '/scan2.tsv', 'w') as f:
    f.write('object\tsymbol\trole\tselection\tsize\th_full\th_self\th_target\n')
    for k, fn in enumerate(files):
        a = fn[:-4]; lf = leaf.get(a); keep = want | ({lf} if lf else set())
        try: r = read(FL + '/obj/' + fn, keep)
        except Exception as x: print('unreadable', fn, x, file=sys.stderr); continue
        for n, se, sz, hf, hs, ht in r:
            role = ('both' if n in want else 'leaf') if n == lf else 'sym'
            f.write('%s\t%s\t%s\t%s\t%d\t%s\t%s\t%s\n' % (a, n, role, se, sz, hf, hs, ht))
        if k % 10000 == 0: print('read', k, file=sys.stderr, flush=True)
print('done', len(files), 'leaves', len(leaf), file=sys.stderr)
