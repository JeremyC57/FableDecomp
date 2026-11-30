#!/usr/bin/env python3
"""layout505.py <b> (NF506: layout488 reading batches/<b>/selfren.tsv for the old self, new rows from batches/<b>/rows, outputs in batches/<b>/evidence/layout).
layout488.py <newdir> <addr...>: the R484-1 layout condition (NF486 ruling). clang MS-ABI record layout of the self's class (qualified
from the pool's old self mangling) in the HEAD source v <newdir>/<addr>.cpp. A probe `typedef char z488[sizeof(Q)];` is appended at file
end so the layout is computed. Verdict SAME (every dumped line of Q's record equal, vfptr and sizeof included) / DIFF / NO_DUMP.
Writes <newdir>/layout_<addr>.txt (both dumps) and prints one line per row; TSV to <newdir>/LAYOUT.tsv."""
import sys, os, re, subprocess
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
A = str(nf.A); R = '/home/user/FableDecomp'; S = str(nf.S)
CL = ['clang++', '-target', 'i686-pc-windows-msvc', '-fms-extensions', '-fms-compatibility', '-fms-compatibility-version=13.10', '-fsyntax-only',
      '-w', '-Wno-address-of-temporary', '-Xclang', '-fno-wchar', *(['-I' + os.environ['LAYOUT_OV']] if os.environ.get('LAYOUT_OV') else []), '-I' + R + '/rebuild/include', '-I' + R + '/rebuild/src/compiled',
      '-isystem', S + '/wine/vc71/include', '-Xclang', '-fdump-record-layouts']
b = sys.argv[1]; B = A + '/batches/' + b
pool = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(B + '/selfren.tsv') if l.strip()}
def qual(m):
    body = m[1:].split('@@')[0].split('@')       # name, scope innermost .. outermost
    return '::'.join(reversed(body[1:]))
def dump(src, q, tag, a, d):
    t = open(src, encoding='utf-8').read() + '\ntypedef char z488_layout_probe[sizeof(%s)];\n' % q
    p = os.path.join(d, '_lay_%s_%s.cpp' % (a, tag)); open(p, 'w', encoding='utf-8').write(t)
    # compile from the source's own directory so relative includes resolve as in the original
    r = subprocess.run(CL + ['-I' + os.path.dirname(str(nf.src_of(a))), p], capture_output=True, text=True, timeout=300)
    os.replace(p, p + '.txt')   # keep the probe source as text (no compile input left behind)
    out = r.stdout; blocks = out.split('*** Dumping AST Record Layout')
    for b in blocks[1:]:
        ls = [l for l in b.strip('\n').splitlines()]
        if ls and re.match(r'\s*0 \| (class|struct) %s( \(empty\))?$' % re.escape(q), ls[0]):
            end = next((i for i, l in enumerate(ls) if l.strip() == ''), len(ls))
            return '\n'.join(ls[:end]), [l for l in r.stderr.splitlines() if ' error: ' in l]
    return None, [l for l in r.stderr.splitlines() if ' error: ' in l]
nd = B + '/evidence/layout'; os.makedirs(nd, exist_ok=True); addrs = list(pool); rd = B + '/rows'
res = []
for a in addrs:
    q = qual(pool[a][1])
    h, eh = dump(str(nf.src_of(a)), q, 'H', a, nd); n, en = dump(os.path.join(rd, a + '.cpp'), q, 'N', a, nd)
    if h is None or n is None: v = 'NO_DUMP'
    else: v = 'SAME' if h == n else 'DIFF'
    sz = lambda x: (re.search(r'sizeof=(\d+)', x or '') or [None, '?'])[1]
    open(os.path.join(nd, 'layout_%s.txt' % a), 'w').write('== HEAD %s\n%s\n%s\n== NEW\n%s\n%s\n' % (q, h, '\n'.join(eh[:3]), n, '\n'.join(en[:3])))
    res.append((a, v, q, sz(h), sz(n), (eh + en)[:1]))
    print(a, v, q, 'sizeof', sz(h), '->', sz(n), (eh + en)[:1])
with open(os.path.join(nd, 'LAYOUT.tsv'), 'a') as f:
    for a, v, q, s1, s2, e in res: f.write('%s\t%s\t%s\t%s\t%s\t%s\n' % (a, v, q, s1, s2, (e[0][-150:] if e else '')))
