#!/usr/bin/env python3
"""viaspec486.py: step 2 (R484-5) specs. For each via row (work/via_rows.tsv, not reserved / T3 / NF487 / locked), the direct (RTTI primary)
base's header; candidate define blocks = the landed includers' define sets filtered to the macros the header's include chain tests
(#if/#ifdef/defined()), most common first; writes work/via_v<k>.spec (k = 1, 2) + blocks.json keys `<h>|<filtered macros>`."""
import os, re, json, glob, collections
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); R = '/home/user/FableDecomp'; I = R + '/rebuild/include/'
blocks = json.load(open(A + '/work/blocks.json'))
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
    T = tested(h); inc = '#include "engine/%s"' % h; c = collections.Counter(); w = {}
    for f in srcs:
        if f not in txt: txt[f] = open(f, encoding='utf-8', errors='replace').read()
        i = txt[f].find(inc)
        if i < 0: continue
        d = tuple(sorted(set(re.findall(r'^\s*#define\s+(FABLE_\w+)\s*$', txt[f][:i], re.M)) & T))
        c[d] += 1; w.setdefault(d, os.path.relpath(f, R + '/rebuild/src/compiled'))
    return [(d, n, w[d]) for d, n in c.most_common()]
skip = set(open(A + '/work/reserved486.txt').read().split()) | set(open(A + '/work/t3mention486.txt').read().split())
po = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(A + '/work/pool_open.tsv')}
spec = {1: [], 2: []}; rep = []
for l in open(A + '/work/via_rows.tsv'):
    a, cls, M, base, h = l.rstrip('\n').split('\t')[:5]
    p = po[a]
    if a in skip or p[3] or p[4]: rep.append('%s\tSKIP stay-off' % a); continue
    if h == 'NO_HEADER': rep.append('%s\tNO_HEADER %s' % (a, base)); continue
    ss = sets_for(h); leaf = cls.split('::')[-1]
    for k in (1, 2):
        if len(ss) >= k:
            d = ss[k - 1][0]; key = '%s|%s' % (h, ','.join(d))
            blocks.setdefault(key, [ss[k - 1][2], ['#define %s' % x for x in d] + ['#include "engine/%s"' % h]])
            spec[k].append('\t'.join([a, leaf, '-', base, key, '']))
    rep.append('%s\t%s\t%s' % (a, h, ' || '.join('%d:%s' % (n, ','.join(d)) for d, n, w in ss[:3])))
json.dump(blocks, open(A + '/work/blocks.json', 'w'), indent=0)
for k in spec: open(A + '/work/via_v%d.spec' % k, 'w').write('\n'.join(spec[k]) + '\n')
open(A + '/work/via_spec_report.tsv', 'w').write('\n'.join(rep) + '\n'); print('\n'.join(rep))
