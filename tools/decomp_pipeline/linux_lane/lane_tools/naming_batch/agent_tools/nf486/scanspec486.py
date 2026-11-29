#!/usr/bin/env python3
"""scanspec486.py: step 3 scan spec. Every open pool row (work/pool_open.tsv) on route B-stub-same / B-stub-renamed / B-nobase (direct base =
declaring base), not stay-off (reserved, T3 mention, NF487, a lock not ours), not in my batches -> work/scan.spec (port484 format: address
leaf stub base block_key). Stub from the TRIAGE reason (`local base `public X``); block key `<header>|<guards>` from the reason's guards."""
import os, re, csv, json, glob
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
blocks = json.load(open(A + '/work/blocks.json'))
t = {r['address']: r for r in csv.DictReader(open(A + '/input/TRIAGE.tsv'), delimiter='\t')}
po = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(A + '/work/pool_open.tsv')}
skip = set(open(A + '/work/reserved486.txt').read().split()) | set(open(A + '/work/t3mention486.txt').read().split())
mine = set()
for f in glob.glob(A + '/batches/b*/rows.txt') + glob.glob(A + '/batches/b*/rows_held.txt'): mine |= set(open(f).read().split())
out, rep = [], []
for a, p in po.items():
    if a == 'address' or p[1] != 'open': continue
    r = t[a]; rt = r['route']
    if rt not in ('B-stub-same', 'B-stub-renamed', 'B-nobase'): continue
    if rt == 'B-nobase' and r['nf484_base_link'] != 'direct': continue
    if a in skip or a in mine or p[4] or (p[3] and p[3] != 'NF486'): rep.append((a, 'stay-off')); continue
    cls, h = r['declaring'].split('|')
    g = re.search(r'guards ([^)]*)\)', r['reason']); guards = '' if not g or g.group(1).strip() == 'none' else ','.join(sorted(x.strip() for x in g.group(1).split(',')))
    key = '%s|%s' % (h, guards)
    if key not in blocks:
        ks = [k for k in blocks if k.split('|')[0] == h]
        if not ks: rep.append((a, 'no block ' + key)); continue
        key = ks[0]
    stub = '-'
    if rt != 'B-nobase':
        m = re.search(r'local base `(?:public |protected |private )?([\w:]+)', r['reason'])
        if not m: rep.append((a, 'no stub')); continue
        stub = m.group(1).split('::')[-1]
    out.append('\t'.join([a, r['class'].split('::')[-1], stub, cls, key, '']))
open(A + '/work/scan.spec', 'w').write('\n'.join(out) + '\n')
open(A + '/work/scan_spec_skips.tsv', 'w').write('\n'.join('\t'.join(x) for x in rep) + '\n')
print(len(out), 'spec rows;', len(rep), 'skipped')
