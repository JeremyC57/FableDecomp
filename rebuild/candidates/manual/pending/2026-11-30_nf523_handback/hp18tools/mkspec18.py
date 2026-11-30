#!/usr/bin/env python3
"""mkspec18.py (HP18: <leaf> may be <head leaf>|<new leaf>; else mkspec15.py) <out.json> <addr>:<len>:<head.obj>:<new.obj>:<leaf>:<src> ...: tracker spec units with relpairs_old / relpairs_new from
reloc_identity.check (data references included) on each object's leaf v retail (bytes read from FABLE_EXE, never written). Optional
--catalog=<tsv> (addr<TAB>name lines). Repo root, lane env, python3 -I -B."""
import sys, os, json, csv; csv.field_size_limit(1 << 30)
sys.path.insert(0, 'tools/decomp_pipeline'); import reloc_identity as RI
out = sys.argv[1]; units = []; cat = []
for arg in sys.argv[2:]:
    if arg.startswith('--catalog='):
        cat = [l.split('\t')[:2] for l in open(arg[10:]).read().splitlines() if l.strip()]; continue
    a, n, h, nw, lf, src = arg.split(":", 5); lfs = lf.split("|") * (2 if "|" not in lf else 1)
    retail = RI.retail_bytes(os.environ['FABLE_EXE'], int(a, 16), int(n))
    pr = []
    for o, lf in zip((h, nw), lfs):
        hard, warn, pairs = RI.check('/home/user/FableDecomp', os.environ.get('FABLE_OBJDUMP', 'objdump'), o, lf, a, retail)
        pr.append(sorted(set((p[2], f'{p[3]:08x}' if isinstance(p[3], int) else str(p[3])) for p in pairs)))
    units.append({'addr': a, 'src': src, 'relpairs_old': [list(x) for x in pr[0]], 'relpairs_new': [list(x) for x in pr[1]]})
    print(a, len(pr[0]), len(pr[1]), 'same' if pr[0] == pr[1] else 'differ')
spec = {'units': units}
if cat: spec['catalog'] = cat
json.dump(spec, open(out, 'w'), indent=1)
