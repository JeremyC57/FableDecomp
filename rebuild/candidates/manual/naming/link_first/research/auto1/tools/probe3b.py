#!/usr/bin/env python3
"""probe3b.py OUT.jsonl ADDR... : second thin-home compile check (AUTO1 run 2, after P3's first build): the --hthin proof also refuses a
thin home that inherits a STRONG DATA definition from the binder's unit (a global the binder row defines: 0x006DA140 in P3). probe3.py
counted strong functions only. For each row: the binder's source compiled with the target's flags -> external data symbols defined
outside a pick-any COMDAT (not string literals, vftables or RTTI records, which are pick-any)."""
import sys, os, json, struct
sys.dont_write_bytecode = True
S = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
sys.path.insert(0, S + '/auto1/tools')
import probe2 as P2
T3 = P2.T3; coff = P2.coff
rows = {json.loads(l)['T']: json.loads(l) for l in open(os.environ.get('PROBE3_SRC', S + '/auto1/work/probe3.jsonl'))}
done = set(json.loads(l)['T'] for l in open(sys.argv[1])) if os.path.exists(sys.argv[1]) else set()
w = open(sys.argv[1], 'a')
for a in sys.argv[2:]:
    if a in done or a not in rows: continue
    r = rows[a]; Bp = T3.par(r['B']); src = open(T3.rowpath(Bp), errors='replace').read()
    ob = P2.cc(src, a, a + '.thin', 300); out = dict(T=a)
    if not ob: out['err'] = 'compile'
    else:
        o = coff.Obj(ob); sd = []
        for s, (sec, val, typ) in o.defs.items():
            if (typ >> 4) == 2 or '?A0x' in s or s.startswith('??_C@') or s.startswith('$') or s.startswith('.'): continue
            ch = o.secs[sec - 1][9]; comdat = bool(ch & 0x1000); sel = o.sel.get(sec, 0) if comdat else 0
            if not comdat or sel == 1: sd.append(s)
        out['strong_data'] = sd[:6]; out['n_strong_data'] = len(sd); os.unlink(ob)
    w.write(json.dumps(out) + '\n'); w.flush(); print(a, out.get('err', ''), out.get('n_strong_data'), flush=True)
