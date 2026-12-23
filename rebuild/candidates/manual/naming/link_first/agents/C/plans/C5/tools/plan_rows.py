#!/usr/bin/env python3
"""plan_rows.py: runs fix_row.fix over every emitter row (text only, no compile) and says per (table, row) what the row needs:
script (the row's own model of the class becomes complete), header (class from a shared header), unit (the row includes another row), needs_base, flat, none.
Writes tmp/ROWPLAN.tsv and tmp/new/<row>.cpp."""
import collections, csv, glob, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import fix_row as F, slottab as ST, rowmodel as RM
em = list(csv.DictReader(open(ST.T + '/EMITTERS.tsv'), delimiter='\t')); O = ST.T + '/new'; os.makedirs(O, exist_ok=True); res = {}
for a in sorted({r['row'] for r in em}):
    f = next((r['file'] for r in em if r['row'] == a), '')
    if not f: continue
    t = open(ST.W + '/' + f, encoding='utf-8', errors='replace', newline='').read().replace('\r\n', '\n')
    try: o, d, l, r = F.fix(t)
    except Exception as x: res[a] = ('EXC %r' % x, [], [], {}); continue
    if d: open(f'{O}/{a}.cpp', 'w').write(re.sub(r'\n([ \t]*\n)+(?=[ \t]*(\n|virtual|public:|protected:|private:))', '\n', o))
    res[a] = ('', d, l, r)
def chain(c, left):
    """a base of c that the script had to leave alone"""
    q = c; L = []
    while q:
        r = F.roots(q) if F.decl.V(q) else []; q = F.pdbname(r[0]) if r else None
        if r and r[0] in left: L.append(r[0] + ': ' + left[r[0]])
    return L
out = []
for r in em:
    a = r['row']; c, b = ST.pdbclass(r['table']); n = c.split('::')[-1]
    src = open(ST.W + '/' + r['file'], errors='replace').read() if r['file'] else ''
    real = re.match(r'\?\?_7(\w+)@', r['table'])[1]
    if (real != n or 'N_00' in r['table'] or 'FableCons' in r['table']) and not re.search(r'\b%s\b' % (real if real != n else re.search(r'(N_\w+|FableCons_\w+)', r['table'])[1]), src): continue    # the row holds the real class's table
    if a not in res: out.append((r['table'], a, 'no file', '', r['held'], r['how'])); continue
    e, d, l, ren = res[a]; left = dict(l); real = re.match(r'\?\?_7(\w+)@', r['table'])[1]
    if e: k = e
    elif n in d and real == n: k = 'script' if not chain(c, left) else 'needs_base'
    elif n in left: k = 'needs_base' if 'base' in left[n] else 'flat'
    elif real != n and re.search(r'\b(class|struct)\s+%s\b[^;{]*\{' % real, open(ST.W + '/' + r['file'], errors='replace').read()): k = 'standin_class'
    elif 'unit:' in r['model']: k = 'unit'
    elif 'header' in r['model']: k = 'header'
    elif 'local' in r['model']: k = 'local_other'
    else: k = 'none'
    out.append((r['table'], a, k, left.get(n, '') or '; '.join(chain(c, left)) or r['model'], r['held'], r['how']))
open(ST.T + '/ROWPLAN.tsv', 'w').write('table\trow\tneed\tnote\theld\thow\n' + ''.join('\t'.join(x) + '\n' for x in out))
print(collections.Counter(x[2] for x in out)); print('rows', len(res)); bt = collections.defaultdict(set)
for x in out: bt[x[0]].add(x[2])
print('tables with a script row', sum('script' in v for v in bt.values()), 'of', len(bt)); print(collections.Counter(' '.join(sorted(v)) for v in bt.values() if 'script' not in v))
