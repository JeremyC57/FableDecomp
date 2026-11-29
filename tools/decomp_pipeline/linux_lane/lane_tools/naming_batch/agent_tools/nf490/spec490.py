#!/usr/bin/env python3
"""spec490.py (NF490 step 1): port490 specs for the 6 GEN_CRASH rows. Base = the DIRECT (RTTI primary) base (rtti_bases.tsv); block key =
`<direct header>|<macros>` where macros = the row's original guards (NF486 scan.spec key) UNION each landed define set of the direct
header filtered to the macros its include chain tests (viaspec486.sets_for, most common first) -> work/g1_v<k>.spec (k = 1..3)."""
import os, re, sys, glob, collections
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); R = '/home/user/FableDecomp'; I = R + '/rebuild/include/'
S = os.path.dirname(os.path.dirname(A))
def chain(h, seen=None):
    seen = seen if seen is not None else set()
    if h in seen or not os.path.exists(I + h): return seen
    seen.add(h)
    for m in re.findall(r'#include\s*"([^"]+)"', open(I + h, encoding='utf-8', errors='replace').read()): chain(m, seen)
    return seen
def tested(h):
    s = set()
    for f in chain('engine/' + h):
        t = open(I + f, encoding='utf-8', errors='replace').read()
        for l in re.findall(r'^\s*#\s*(?:if|ifdef|ifndef|elif)\b(.*)$', t, re.M): s.update(re.findall(r'\b(FABLE_\w+)', l))
    return s
srcs = glob.glob(R + '/rebuild/src/compiled/**/*.cpp', recursive=True); txt = {}
def sets_for(h):
    T = tested(h); inc = '#include "engine/%s"' % h; c = collections.Counter()
    for f in srcs:
        if f not in txt: txt[f] = open(f, encoding='utf-8', errors='replace').read()
        i = txt[f].find(inc)
        if i < 0: continue
        c[tuple(sorted(set(re.findall(r'^\s*#define\s+(FABLE_\w+)\s*$', txt[f][:i], re.M)) & T))] += 1
    return [d for d, n in c.most_common()]
rb = {}
for l in open(R + '/ghidra_out/rtti_bases.tsv'):
    f = l.rstrip('\n').split('\t')
    if len(f) >= 4: rb.setdefault(f[1], f[3].split(';')[0].split('@')[0])
orig = {}
for sp in [S + '/w22/agentNF486/work/scan.spec', S + '/w22/agentNF488/work/gsr.spec']:
    for l in open(sp):
        f = l.rstrip('\n').split('\t')
        if len(f) >= 5: orig[f[0]] = f
rows = sys.argv[1:]
out = {1: [], 2: [], 3: []}
for a in rows:
    _, leaf, stub, base0, key0 = orig[a][:5]
    db = rb[leaf]; h = db + '.h'
    g0 = set(x for x in key0.split('|')[1].split(',') if x)
    ss = sets_for(h) or [()]
    for k in (1, 2, 3):
        if len(ss) < k: continue
        ms = sorted(g0 | set(ss[k - 1]))
        out[k].append('\t'.join([a, leaf, stub, db, '%s|%s' % (h, ','.join(ms)), '']))
    print(a, leaf, 'stub', stub, 'direct', db, 'sets', len(ss))
for k in out: open(A + '/work/g1_v%d.spec' % k, 'w').write('\n'.join(out[k]) + '\n')
