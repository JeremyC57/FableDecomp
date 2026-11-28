#!/usr/bin/env python3
"""sandbox482.py <sandbox dir> <batch...>: sandbox480.py plus rebuild/oracles/self_symbols.tsv as a real COPY with each batch's
SELF_SYMBOLS.tsv (ACCEPT rows) applied (column 2 = the new self symbol, column 3 = its grade), since the tracker reads the self from it.
Original: a shadow repo for the tracker dry run. Top-level repo entries are symlinked, except:
rebuild/ (a real dir of symlinks), rebuild/src/compiled/<xx>/<yy>/ shards holding a batch row (real dirs: per-file symlinks, the batch
rows copied in), rebuild/oracles/ (real dir of symlinks with reloc_bindings.tsv a real COPY), tools/decomp_pipeline/naming_status.py
copied (its ROOT is two levels up). Then applies each batch's TABLE_CHANGES + HAND_TABLE_CHANGES with FABLE_ROOT=<sandbox> (apply_table
copy; the repo table is never opened for writing) and runs the tracker with --out <sandbox>/status --dump-rec."""
import os, sys, shutil, subprocess, glob
R = '/home/user/FableDecomp'; A = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sb = os.path.abspath(sys.argv[1]); bs = sys.argv[2:]
sys.path.insert(0, A + '/tools'); import nf
os.makedirs(sb, exist_ok=True)
def mirror(src, dst, keep=()):
    os.makedirs(dst, exist_ok=True)
    for e in os.listdir(src):
        if e in keep: continue
        if not os.path.lexists(dst + '/' + e): os.symlink(src + '/' + e, dst + '/' + e)
mirror(R, sb, keep=('rebuild', 'tools'))
mirror(R + '/rebuild', sb + '/rebuild', keep=('src', 'oracles'))
mirror(R + '/rebuild/src', sb + '/rebuild/src', keep=('compiled',))
mirror(R + '/tools', sb + '/tools', keep=('decomp_pipeline',))
mirror(R + '/tools/decomp_pipeline', sb + '/tools/decomp_pipeline', keep=('naming_status.py',))
shutil.copy(R + '/tools/decomp_pipeline/naming_status.py', sb + '/tools/decomp_pipeline/naming_status.py')
mirror(R + '/rebuild/oracles', sb + '/rebuild/oracles', keep=('reloc_bindings.tsv', 'self_symbols.tsv'))
shutil.copy(R + '/rebuild/oracles/reloc_bindings.tsv', sb + '/rebuild/oracles/reloc_bindings.tsv')
rows = {}
for b in bs:
    if not os.path.exists(A + '/batches/%s/rows.txt' % b): continue
    for a in open(A + '/batches/%s/rows.txt' % b).read().split():
        import csv
        v = {r['address']: r['verdict'] for r in csv.DictReader(open(A + '/batches/%s/RESULTS.tsv' % b), delimiter='\t')}
        if v.get(a) == 'ACCEPT': rows[a] = A + '/batches/%s/rows/%s.cpp' % (b, a)
shards = {}
for a, f in rows.items():
    rel = str(nf.src_of(a)).split('/rebuild/src/compiled/')[1]; shards.setdefault(os.path.dirname(rel), []).append((rel, f))
mirror(R + '/rebuild/src/compiled', sb + '/rebuild/src/compiled', keep=tuple({s.split('/')[0] for s in shards}))
for s, L in shards.items():
    top = s.split('/')[0]; mirror(R + '/rebuild/src/compiled/' + top, sb + '/rebuild/src/compiled/' + top, keep=tuple({x.split('/')[1] for x in shards if x.split('/')[0] == top}))
    mirror(R + '/rebuild/src/compiled/' + s, sb + '/rebuild/src/compiled/' + s, keep=tuple(os.path.basename(r) for r, _ in L))
    for r, f in L: shutil.copy(f, sb + '/rebuild/src/compiled/' + r)
assert not os.path.islink(sb + '/rebuild/oracles/reloc_bindings.tsv')
import csv
ssn = {}
for b in bs:
    p = A + '/batches/%s/SELF_SYMBOLS.tsv' % b
    if os.path.exists(p):
        for r in csv.DictReader(open(p), delimiter='\t'):
            if r['address'] in rows: ssn[r['address']] = (r['symbol'], r['status'])
L = open(R + '/rebuild/oracles/self_symbols.tsv', encoding='utf-8').read().split('\n'); n = 0
for i, l in enumerate(L):
    q = l.split('\t')
    if q[0] in ssn:
        q[1], q[2] = ssn[q[0]]; L[i] = '\t'.join(q); n += 1
open(sb + '/rebuild/oracles/self_symbols.tsv', 'w', encoding='utf-8').write('\n'.join(L))
print('self_symbols lines replaced', n, 'of', len(ssn))
for b in bs:
    for n in ('TABLE_CHANGES.tsv', 'HAND_TABLE_CHANGES.tsv'):
        p = A + '/batches/%s/%s' % (b, n)
        if os.path.exists(p) and len(open(p).read().splitlines()) > 1:
            r = subprocess.run([sys.executable, '-B', A + '/tools/apply_table_copy.py', p], capture_output=True, text=True, env=dict(os.environ, FABLE_ROOT=sb))
            print(b, n, r.stdout.strip()[-300:], r.stderr.strip()[-200:])
r = subprocess.run([sys.executable, '-B', sb + '/tools/decomp_pipeline/naming_status.py', '--out', sb + '/status', '--dump-rec', sb + '/status/rec.json'], capture_output=True, text=True, cwd=sb)
print(r.stdout[-600:], r.stderr[-300:])
