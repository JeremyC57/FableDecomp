#!/usr/bin/env python3
"""idx3.py ROOT OUT.pkl : census-binding index at a tree (FZ2 idx.py, ROOT parameterised). For every catalog row whose HEAD source has a
census cache entry ($S/census/cache/<addr>.<sha1>.tsv) record grade, self, bindings (sym -> target) and the reverse index target -> binders.
Rows with no entry for their current source are listed as 'stale' (census refresh not yet at them)."""
import re, os, sys, hashlib, collections, pickle
S = os.environ.get('S', '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad')
ROOT, OUT = sys.argv[1], sys.argv[2]
ps = open(ROOT + "/rebuild/build_candidates.ps1", encoding="utf-8-sig").read()
ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if "Address" in kv: ent[kv["Address"].lower().replace('0x', '')] = kv
rec = {}; stale = []
for a, kv in ent.items():
    p = ROOT + "/rebuild/src/compiled/" + kv["Source"]
    try: b = open(p, 'rb').read()
    except OSError: continue
    sha = hashlib.sha1(b).hexdigest()
    f = f'{S}/census/cache/{a}.{sha}.tsv'
    if not os.path.exists(f): stale.append(a); continue
    L = open(f, encoding='utf-8', errors='replace').read().split('\n')
    h = L[0].split('\t')
    binds = [tuple(x.split('\t')[:2]) for x in L[1:] if '\t' in x]
    rec[a] = dict(grade=h[1] if len(h) > 1 else '', self=h[4] if len(h) > 4 else '', binds=binds, src=kv["Source"],
                  flags=kv.get("CompilerFlags", ""), comp=kv.get("Compiler", ""))
rev = collections.defaultdict(list)
for a, r in rec.items():
    for sym, t in r['binds']: rev[t].append((a, sym))
pickle.dump((ent, rec, dict(rev), stale), open(OUT, 'wb'))
print(len(ent), 'catalog rows;', len(rec), 'indexed;', len(stale), 'stale (no cache entry for the current source)')
