#!/usr/bin/env python3
"""do_row.py ROW [...] : the editor's tool. For each row the forms in this order, the first one that keeps the row's own function byte for byte (RELOCATION_MATCH)
AND makes every engine table of its object right wins:
  V  the class comes from its shared header: the switch of the block is defined above the first include
  H  missing bases from the shared headers (blocks/ first), the row's own models completed; when a header brings a class the row models itself (C2011), the
     row's model goes and the form is tried again (H-<class>)
  M  as H, only the classes of the listed tables and their bases are completed
  B  the row's local models of the bases go too, their shared headers come
  L  the same with the missing bases written in the row (gains a model: the header policy may refuse it, then finish form H by hand)
Writes tmp/done/<row>.cpp and prints one line per row: row, form, grade, tables. Compiles through cc.py; nothing is landed."""
import contextlib, glob, io, os, re, sys
R = os.environ['S'] + '/research/C5'; A = [os.path.basename(x)[-12:-4] if x.endswith('.cpp') else x for x in sys.argv[1:] if not x.startswith('--')]
sys.argv = [sys.argv[0], '--hb', '--vt']; os.environ['FABLE_HDR_OVERLAY'] = R + '/blocks'
sys.path.insert(0, R + '/tools')
import fix_row as F, rowmodel as RM, cc, decl
def drop(t, k):
    for c in RM.classes(t):
        if c.name.split('::')[-1] == k:
            b = RM.blank(t); e = b.find(';', c.close) + 1; return t[:c.start] + '/* %s: from the shared header */' % k + t[e:]
def grade(a, t):
    p = R + '/tmp/try/%s.cpp' % a; os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'w').write(t); o = io.StringIO()
    with contextlib.redirect_stdout(o): r = cc.one(p)
    m = re.search(r"C2011: '(?:\w+::)*(\w+)'", o.getvalue()); return r[1], r[2], m and m[1], o.getvalue()
def switches(a, t):
    """form V: the class comes from its shared header; the block's switch (or the present header's complete one) goes above the first include"""
    import csv, slottab as ST
    out = []
    for x in csv.DictReader(open(R + '/tmp/EMITTERS.tsv'), delimiter='\t'):
        if x['row'] != a or x['how'] == 'dtor_slot': continue
        c = ST.pdbclass(x['table'])[0]; h = F.hdrs().get(c)
        if h and h[1] and h[0] in t: out += [m for m in h[1].split('\n#define ') if m not in out and not re.search(r'#\s*define\s+%s\b' % m, t)]
    i = re.search(r'^[ \t]*#', t, re.M)
    return t[:i.start()] + ''.join('#ifndef %s\n#define %s\n#endif\n' % (m, m) for m in out) + t[i.start():] if out and i else None
def wanted(a):
    """the classes of the row's listed tables and all their bases"""
    import csv, slottab as ST
    out = set(); st = [ST.pdbclass(x['table'])[0] for x in csv.DictReader(open(R + '/tmp/EMITTERS.tsv'), delimiter='\t') if x['row'] == a]
    while st:
        q = st.pop(); out.add(q.split('::')[-1].split('<')[0]); st += [b for b, o in decl.V(q).rec(q)[0]] if decl.V(q) else []
    return out
def tidy(o):
    if re.search(r'template\s*<class TKey, class TParam>\s*class CParticleUpdateParamCallback', o): o = re.sub(r'public CParticleUpdateParamCallback(?=\s*[{,])', 'public CParticleUpdateParamCallback<unsigned long, unsigned long>', o)
    return re.sub(r'\n([ \t]*\n)+(?=[ \t]*(\n|virtual|public:|protected:|private:))', '\n', o)
HANDTEXT = R + '/hand_rows'                                 # rows finished by hand: their text is graded as form T
def row(a):
    h = HANDTEXT + '/%s.cpp' % a
    if os.path.exists(h):
        t = open(h).read(); g, tb, red, out = grade(a, t); vals = [v for v in tb.values() if v]; ok = g in ('RELOCATION_MATCH', 'MATCH') and vals and all(v.startswith('right') for v in vals)
        if ok: os.makedirs(R + '/tmp/done', exist_ok=True); open(R + '/tmp/done/%s.cpp' % a, 'w').write(t)
        return (a, 'T', g, '; '.join('%s %s' % (k, v) for k, v in tb.items() if v), '' if g != 'SRC_FAIL' else out.strip().split('\n')[-1][-160:], 'OK' if ok else 'no')
    f = glob.glob(f'{F.W}/rebuild/src/compiled/{a[:2]}/{a[2:4]}/*_{a}.cpp')[0]; t = open(f, encoding='utf-8', errors='replace', newline='').read().replace('\r\n', '\n'); best = None
    v = switches(a, t)
    if v:
        g, tb, red, out = grade(a, v); vals = [x for x in tb.values() if x]; best = (a, 'V', g, '; '.join('%s %s' % (k, x) for k, x in tb.items() if x), out.strip().split('\n')[-1][-200:] if g == 'SRC_FAIL' else '')
        if g in ('RELOCATION_MATCH', 'MATCH') and vals and all(x.startswith('right') for x in vals): os.makedirs(R + '/tmp/done', exist_ok=True); open(R + '/tmp/done/%s.cpp' % a, 'w').write(v); return best + ('OK',)
        F.HB = True; t2, d2, l2, r2 = F.fix(t)
        if not d2: return best + ('no',)
    import newlocal as NL
    base_locals = None; second = None
    for form in 'IJHMBL':                                    # I, J: as H and M, bases with only a destructor from their shared headers too
        F.INCSTUB = form in 'IJ'; kind = {'I': 'H', 'J': 'M'}.get(form, form)
        F.ONLY = wanted(a) if kind == 'M' else set()
        F.HB = form != 'L'; src = t
        if form == 'B':                                      # the row's own models of the bases go, the shared headers come
            cs = RM.classes(t); bs = set(); nm = {c.name.split('::')[-1] for c in cs}
            for c in cs:
                q = F.pdbname(c.name.split('::')[-1]); st = [q] if q and not F.plain(q) else []
                while st:
                    for y in F.roots(st.pop()):
                        y = F.pdbname(y.split('::')[-1]) or y; st.append(y) if F.decl.V(y) else None; bs.add(y.split('::')[-1])
            if not bs & nm: continue
            src, hd = F.toheader(t, nm - bs, True)
            if not hd: continue
        n, d, l, r = F.fix(src); added = dict(F.fix.added)
        if form == 'L' and not added: continue
        n = tidy(n) if d else n; tag = form
        for _ in range(7):
            g, tb, red, out = grade(a, n); vals = [v for v in tb.values() if v]; ok = g in ('RELOCATION_MATCH', 'MATCH') and vals and all(v.startswith('right') for v in vals)
            res = (a, tag, g, '; '.join('%s %s' % (k, v) for k, v in tb.items() if v), ' '.join('%s: %s.' % x for x in l if x[0] in str(tb))); best = best or res
            if ok:
                loc = NL.new(a, n)
                if not loc: os.makedirs(R + '/tmp/done', exist_ok=True); open(R + '/tmp/done/%s.cpp' % a, 'w').write(n); return res + ('OK',)
                if second is None or len(loc) < len(second[2]): second = (res, n, loc)
                break
            if g in ('RELOCATION_MATCH', 'MATCH'): best = res
            if g != 'SRC_FAIL' or form == 'L' or not red: break
            m = drop(n, red)
            if not m: break
            n = m; tag += '-' + red
        if g == 'SRC_FAIL' and best[2] == 'SRC_FAIL': best = res[:4] + (out.strip().split('\n')[-1][-160:],)
    if second:                                               # right, but only with class models written in the row: the header rule makes it hand work
        os.makedirs(R + '/tmp/done', exist_ok=True); open(R + '/tmp/done/%s.cpp' % a, 'w').write(second[1]); r = second[0]; return r[:4] + ('new local models: ' + ' '.join(second[2]),) + ('OKL',)
    return best + ('no',)
if __name__ == '__main__':
    for a in A: print('\t'.join(row(a)), flush=True)
