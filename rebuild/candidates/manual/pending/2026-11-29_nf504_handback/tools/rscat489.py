#!/usr/bin/env python3
"""rscat489.py <changes.tsv>: build work/rscat, a sandbox root like work/rsroot whose rebuild/oracles and build_candidates.ps1 are fresh
copies of the repo's with the coordinator's landing-time changes applied, so the gates can be read as they will be after landing:
<changes.tsv> lines `catalog <addr> <old Module> <new Module>`, `label <addr> <old name> <new name>` (auto-re-candidates.tsv `name`),
`self <addr> <old symbol> <new symbol>` (self_symbols.tsv column 2). Each old value is asserted before it is replaced.
Refuses to run when work/rscat/rebuild/oracles already exists (remove it with naming_batch/clean.py first). Writes only under work/rscat."""
import sys, os, shutil
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); R = '/home/user/FableDecomp'; D = W + '/work/rscat'
if os.path.isdir(D + '/rebuild/oracles'): sys.exit('work/rscat/rebuild/oracles exists: remove it with naming_batch/clean.py first')
os.makedirs(D + '/rebuild/candidates', exist_ok=True)
for x in ('docs', 'ghidra_out', 'refs', 'tools'):
    if not os.path.lexists(D + '/' + x): os.symlink(R + '/' + x, D + '/' + x)
for x in os.listdir(R + '/rebuild'):
    if x in ('build_candidates.ps1', 'candidates', 'oracles'): continue
    if not os.path.lexists(D + '/rebuild/' + x): os.symlink(R + '/rebuild/' + x, D + '/rebuild/' + x)
if not os.path.lexists(D + '/rebuild/candidates/manual'): os.symlink(R + '/rebuild/candidates/manual', D + '/rebuild/candidates/manual')
shutil.copytree(R + '/rebuild/oracles', D + '/rebuild/oracles'); shutil.copy(R + '/rebuild/build_candidates.ps1', D + '/rebuild/build_candidates.ps1')
ch = [l.rstrip('\n').split('\t') for l in open(sys.argv[1]) if l.strip() and not l.startswith('#')]
cat = open(D + '/rebuild/build_candidates.ps1', encoding='utf-8').read()
for k, a, old, new in ch:
    if k == 'catalog':
        pat = "Address = '%s'\n        Module = '%s'" % (a, old); assert pat in cat, (a, old)
        cat = cat.replace(pat, "Address = '%s'\n        Module = '%s'" % (a, new))
open(D + '/rebuild/build_candidates.ps1', 'w', encoding='utf-8').write(cat)
for fn, col, kind in (('auto-re-candidates.tsv', 1, 'label'), ('self_symbols.tsv', 1, 'self')):
    p = D + '/rebuild/oracles/' + fn; L = open(p, encoding='utf-8').read().split('\n')
    for k, a, old, new in ch:
        if k != kind: continue
        hit = [i for i, l in enumerate(L) if l.split('\t')[0] == a]; assert len(hit) == 1, (fn, a)
        f = L[hit[0]].split('\t'); assert f[col] == old, (fn, a, f[col]); f[col] = new; L[hit[0]] = '\t'.join(f)
    open(p, 'w', encoding='utf-8').write('\n'.join(L))
print('rscat', len(ch), 'changes')
