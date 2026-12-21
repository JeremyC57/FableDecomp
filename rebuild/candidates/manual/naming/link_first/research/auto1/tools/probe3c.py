#!/usr/bin/env python3
"""probe3c.py OUT.jsonl ADDR... : third thin-home check (AUTO1 run 2, after P3's builds). The stock --hthin proof compares the HEAD home's
leaf with the thin home's leaf under a map that holds only the leaf pair and $L labels: a callee the two leaves name differently fails it
(14 of P3's 32 homes), and --hand lines are not read on that path. For each row: the HEAD row compiled with its own flags; its leaf's
relocation names against the names of the binder's copy at the same offsets (probe3.jsonl) -> n_diff (0 = the stock tool can prove it)."""
import sys, os, json
sys.dont_write_bytecode = True
S = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
sys.path.insert(0, S + '/auto1/tools')
import probe2 as P2
T3 = P2.T3; coff = P2.coff; rec = T3.rec
rows = {json.loads(l)['T']: json.loads(l) for l in open(os.environ.get('PROBE3_SRC', S + '/auto1/work/probe3.jsonl'))}
done = set(json.loads(l)['T'] for l in open(sys.argv[1])) if os.path.exists(sys.argv[1]) else set()
w = open(sys.argv[1], 'a')
for a in sys.argv[2:]:
    if a in done or a not in rows: continue
    r = rows[a]; out = dict(T=a); ho = P2.head_obj(a)
    if not ho: out['err'] = 'head compile'
    else:
        o = coff.Obj(ho); leaf = rec.get(a, {}).get('self', ''); f = o.func(leaf) if leaf else None
        if not f: out['err'] = 'head leaf not found'
        else:
            hr = {off: nm for off, ty, nm in f[2]}; new = {c['off']: c['sym'] for c in r.get('callees', [])}
            out['n_rel'] = len(new); out['n_diff'] = sum(1 for off, nm in new.items() if hr.get(off) not in (nm, leaf))
            out['n_missing'] = sum(1 for off in new if off not in hr)
        try: os.unlink(ho)
        except OSError: pass
    w.write(json.dumps(out) + '\n'); w.flush(); print(a, out.get('err', ''), out.get('n_rel'), out.get('n_diff'), flush=True)
