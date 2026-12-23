#!/usr/bin/env python3
"""headers.py: state of the shared header of each class of the engine tables and of their bases: which class bodies stand in it under which macros, how many
of the PDB's own virtuals of the class each body declares. Writes tmp/HEADERS.tsv."""
import collections, glob, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import slottab as ST, pdbvirt, claims
W, T = ST.W, ST.T
IDX = collections.defaultdict(list)
for f in glob.glob(W + '/rebuild/include/**/*.h', recursive=True):
    IDX[os.path.basename(f)[:-2]].append(f)
def path(c):
    n = c.split('::'); last = n[-1]
    for k in ('_'.join(n), last):
        for f in IDX.get(k, []): return f
    return ''
def bodies(text, n):
    """[(conditions, base text, body text)] of every `class n ... {` in text, by a line scan over #if/#else"""
    out = []; cond = []; L = text.split('\n'); i = 0
    while i < len(L):
        l = L[i].strip(); m = re.match(r'#\s*(ifdef|ifndef|if|else|elif|endif)\b\s*(.*)', l)
        if m:
            k, a = m[1], re.sub(r'//.*', '', m[2]).strip()
            if k == 'ifdef': cond.append(a)
            elif k == 'ifndef': cond.append('!' + a)
            elif k == 'if': cond.append(a)
            elif k == 'else' and cond: cond[-1] = cond[-1][1:] if cond[-1].startswith('!') else '!' + cond[-1]
            elif k == 'elif' and cond: cond[-1] = a
            elif k == 'endif' and cond: cond.pop()
        else:
            m = re.match(r'(?:.*;\s*)?(?:typedef\s+)?(class|struct)\s+(?:\w+::)*%s\b([^;{(]*)(\{|$)' % re.escape(n), re.sub(r'//.*', '', l))
            if m and ('{' in l or (i + 1 < len(L) and L[i + 1].strip().startswith('{'))):
                j = i; d = 0; b = []; seen = False
                while j < len(L):
                    x = re.sub(r'//.*', '', L[j]); d += x.count('{') - x.count('}'); seen |= '{' in x; b.append(L[j]); j += 1
                    if seen and d <= 0: break
                out.append(([c for c in cond if 'FABLE_ENGINE_' not in c], m[2].strip(), '\n'.join(b)))
        i += 1
    return out
def main():
    P = pdbvirt.load(); v = P['FableWin']; cl = []
    def add(c):
        if c in cl or not v.rec(c): return
        for b, o in v.rec(c)[0]: add(b)
        cl.append(c)
    for r in ST.TAB: add(ST.pdbclass(r['table'])[0])
    rows = []
    for c in cl:
        own = [m for m in v.rec(c)[1] if not m[0].startswith('__')]; names = sorted({'~' if m[0][0] == '~' else m[0] for m in own}); f = path(c)
        if not v.table(c): continue
        bs = bodies(open(f, errors='replace').read(), c.split('::')[-1]) if f else []
        st = []
        for cond, base, b in bs:
            code = re.sub(r'//[^\n]*', '', b); got = [n for n in names if re.search(r'virtual[^;{]*%s' % (r'~' if n == '~' else r'\b%s\s*\(' % n), code)]
            st.append('%s%s :%s %d/%d%s' % ('&'.join(cond) or 'always', '' if 'virtual' in code or ':' in base else ' FLAT', base.strip(': '), len(got), len(names), ' missing ' + ','.join(n for n in names if n not in got) if len(got) < len(names) else ''))
        rows.append((c, ' '.join('%s@%d' % b for b in v.rec(c)[0] if b[1] is not None), os.path.relpath(f, W) if f else '-', claims.header(os.path.relpath(f, W)) if f else '', ' || '.join(st) or 'no body'))
    open(T + '/HEADERS.tsv', 'w').write('class\tbases\theader\theld\tbodies\n' + ''.join('\t'.join(x) + '\n' for x in rows)); print(len(rows))
if __name__ == '__main__': main()
