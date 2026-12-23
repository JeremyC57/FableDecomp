#!/usr/bin/env python3
"""compare_a.py [ROW...]: rows proven by both of us. Compiles my text (tmp/done, blocks/ in front) and A's text (RS3 for_c/C.diff applied in tmp/A, repository headers), one cl at a time, and compares
(1) every class table of the two objects slot by slot by name (??_E = ??_G), (2) every other function whose name has one retail address (landed name, or the ??_G of a table's slot 0 ... n): bytes against
Fable.exe with the relocated fields masked. Appends tmp/COMPARE_A.tsv: row, grade ours, grade A, tables equal / differing slots, only in ours, only in A's, copies ours not retail's, copies A's not retail's.
--fault: two slots of A's tables are swapped and one byte of a copy is changed before the comparison."""
import contextlib, csv, glob, io, os, re, sys, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); AR = sys.argv[1:]; sys.argv = sys.argv[:1]; fault = '--fault' in AR; AR = [x for x in AR if x[0] != '-']
import cc, grade, slottab as ST
L = grade.L; R = os.environ['S'] + '/research/C5'; W = os.environ['FABLE_ROOT']; P = '/home/user/FableDecomp/rebuild/candidates/manual/naming/link_first/name_risk/research/RS3/for_c/PROVEN.tsv'
A = {r['row']: r for r in csv.DictReader(open(P), delimiter='\t', quoting=csv.QUOTE_NONE)}; ge = lambda s: re.sub(r'^\?\?_E', '??_G', s or '')
at = collections.defaultdict(set)
for a, v in ST.selfs.items():
    for n in v: at[ge(n)].add(a)
for x in csv.DictReader(open(R + '/tmp/SLOTTAB.tsv'), delimiter='\t'):
    m = re.match(r'\?\?1(.*@@)([UME])AE@XZ$', x['pdb'].split(' ')[0]) if x['relation'].startswith('dtor') else None
    if m and '6BC' not in x['table']: at['??_G%s%sAEPAXI@Z' % (m[1], m[2])].add(x['fn'])
def fns(b):
    o = L.Obj(b); d = {}
    for nm, sec, val, scl, ty in list(o.syms.values()):
        if sec > 0 and scl == 2 and ty and val == 0: d[ge(nm)] = (bytes(o.data(sec)), [r[0] for r in o.relocs(sec)])
    return d
def bad(b, leaf):
    out = []
    for n, (d, rel) in fns(b).items():
        if n == ge(leaf) or len(at.get(n, ())) != 1: continue
        r = bytearray(ST.E[int(min(at[n]), 16) - 0x400000:][:len(d)]); q = bytearray(d)
        if fault and n.startswith('??_G'): q[0] ^= 1
        for i in rel: r[i:i + 4] = b'\0' * 4; q[i:i + 4] = b'\0' * 4
        if bytes(q).rstrip(b'\xcc\x90') != bytes(r[:len(bytes(q).rstrip(b'\xcc\x90'))]): out.append(n)
    return sorted(out)
def comp(a, text, hdr):
    os.environ.pop('FABLE_HDR_OVERLAY', None); hdr and os.environ.__setitem__('FABLE_HDR_OVERLAY', hdr); p = R + '/tmp/try/%s.cpp' % a; open(p, 'w').write(text); o = R + '/tmp/obj/%s/%s.obj' % (a, a)
    if os.path.exists(o): os.remove(o)
    with contextlib.redirect_stdout(io.StringIO()): g = cc.one(p)[1]
    b = open(o, 'rb').read() if os.path.exists(o) else b''; m = re.search(r'^//\s*Leaf:\s*(\S+)', text, re.M); return g, b, m[1] if m else A[a]['own_function_name'] if a in A else ''
if __name__ == '__main__':
    F = R + '/tmp/COMPARE_A%s.tsv' % ('_FAULT' if fault else ''); done = {l.split('\t')[0] for l in open(F)} if os.path.exists(F) and not AR else set(); st = {l.split('\t')[0]: l.rstrip('\n').split('\t')[5] for l in open(R + '/tmp/batch.tsv')}
    for a in AR or [x for x in st if st[x] != 'no' and x in A and A[x]['verdict'].startswith('proven')]:
        if a in done: continue
        fa = glob.glob(R + '/tmp/A/rebuild/src/compiled/*/*/*_%s.cpp' % a)
        if not fa: open(F, 'a').write(a + '\tno text of A\n'); continue
        g1, b1, l1 = comp(a, open(R + '/tmp/done/%s.cpp' % a).read(), R + '/blocks'); g2, b2, l2 = comp(a, open(fa[0], errors='replace', newline='').read().replace('\r\n', '\n'), None)
        if not b1 or not b2: open(F, 'a').write('\t'.join((a, g1, g2, 'one does not compile', '', '', '', '')) + '\n'); continue
        t1, t2 = grade.tables(b1), grade.tables(b2)
        if fault:
            for v in t2.values():
                if len(v) > 2: v[1], v[2] = v[2], v[1]
        df = []
        for n in sorted(set(t1) & set(t2)):
            for k in range(max(len(t1[n]), len(t2[n]))):
                x = t1[n][k] if k < len(t1[n]) else '(none)'; y = t2[n][k] if k < len(t2[n]) else '(none)'
                if ge(x) != ge(y): df.append('%s slot %d: ours %s, A %s' % (n, k, x, y))
        open(F, 'a').write('\t'.join((a, g1, g2, '%d tables equal' % len(set(t1) & set(t2)) if not df else ' ; '.join(df), ' '.join(sorted(set(t1) - set(t2))), ' '.join(sorted(set(t2) - set(t1))), ' '.join(bad(b1, l1)), ' '.join(bad(b2, l2)), ' ; '.join('%s %s' % (n, (grade.check(n, t1[n])[0] or '?').split(' ')[0]) for n in sorted(t1)), ' ; '.join('%s %s' % (n, (grade.check(n, t2[n])[0] or '?').split(' ')[0]) for n in sorted(t2)))) + '\n')
