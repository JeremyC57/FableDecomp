#!/usr/bin/env python3
"""probe3.py RESULTS.jsonl OUT.jsonl [ADDR...] : size the THIN-HOME form for PID rows (AUTO1 run 2). Instead of generating a new self from
the binder's declarations (tinst3), the self T becomes an Option S thin row of its binder B (`#include "../src/compiled/<B>"`, the
existing pl_hthin.py / respell_batch --hthin route, edit `none`, new_leaf X): B's unit already emits X as a pick-any COMDAT identical to
retail at T. No model is copied, so no LOCAL_MODEL_CLEANUP line and no strict-header refusal. For every row: B's source compiled with
T's catalog flags (a thin row is compiled at its own path with its own flags) ->
  status   MATCH / RELOCATION_MATCH / DIFFER / NOT_EMITTED / COMPILE_FAIL of X against retail at T, and its COMDAT selection
  strong   strong external functions the unit defines other than B's own leaf and T's old self (the thin home would inherit them: the
           --hthin proof refuses that; gate step 6b reads a parent's debt as new)
  vft      vftables the unit defines (step 6 compares the thin home's vtgate2 verdict with the home's HEAD verdict)
  callees / definers : as probe2 (step 8 / step 6b)
plus the name-level classes of tier.py that do not depend on the generator (S, X2, O, third spelling, stand-in token)."""
import sys, os, re, json, csv, struct, collections
sys.dont_write_bytecode = True
S = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
sys.path.insert(0, S + '/auto1/tools')
import probe2 as P2
T3 = P2.T3; coff = P2.coff; rec, rev, ent = T3.rec, T3.rev, T3.ent
sys.path.insert(0, '/home/user/FableDecomp/tools/decomp_pipeline')
from naming_status import STANDIN
selfof = collections.defaultdict(set); tgts = collections.defaultdict(set)
for a_, r_ in rec.items():
    if r_.get('self'): selfof[r_['self']].add(a_)
for t_, l_ in rev.items():
    for b_, s_ in l_: tgts[s_].add(t_)
def nameclass(Ta, X):
    selfs = rec.get(Ta, {}).get('self', '')
    third = sorted(set(x for _, x in rev.get(Ta, []) if x not in (X, selfs)))
    oldb = sorted(set(b for b, x in rev.get(Ta, []) if x == selfs and b != Ta))
    multi = [y for y in third if len(tgts.get(y, ())) > 1]
    if X == selfs: return 'S'
    if selfof.get(X, set()) - {Ta}: return 'X2'
    if oldb: return 'O'
    if STANDIN.search(X): return 'D'
    if third: return 'C_multi' if multi else 'C'
    return 'AB'
def probe(Ta, B, X):
    out = dict(T=Ta, B=B, X=X, nclass=nameclass(Ta, X))
    Bp = T3.par(B); bp = T3.rowpath(Bp)
    if not bp or not os.path.exists(bp): out['status'] = 'NOBINDER'; return out
    if T3.par(Ta) == Bp: out['status'] = 'ALREADY_THIN_OF_B'; return out
    src = open(bp, errors='replace').read()
    ob = P2.cc(src, Ta, Ta + '.thin', 300)
    if not ob: out['status'] = 'COMPILE_FAIL'; return out
    o = coff.Obj(ob); fx = o.func(X)
    if not fx: out['status'] = 'NOT_EMITTED'; os.unlink(ob); return out
    sel, raw, rels = fx; n = len(raw); ret = T3.exe.read(int(Ta, 16), n)
    out['sel'] = sel
    out['status'] = 'MATCH' if raw == ret else ('RELOCATION_MATCH' if coff.mask(raw, rels) == coff.mask(ret, rels) else 'DIFFER')
    out['flagsdiff'] = T3.flags_of(Ta) != T3.flags_of(Bp)
    bself = rec.get(Bp, {}).get('self', ''); tself = rec.get(Ta, {}).get('self', '')
    strong = []
    for s, (sec, val, typ) in o.defs.items():
        if (typ >> 4) != 2 or '?A0x' in s: continue
        f = o.func(s)
        if f and f[0] in (0, 1) and s not in (bself, tself, X): strong.append(s)
    out['strong'] = strong[:8]; out['n_strong'] = len(strong)
    out['vft'] = [s for s in o.defs if s.startswith('??_7')][:6]
    cal = []
    for off, ty, nm in rels:
        if nm == X: continue
        t = P2.target(Ta, off, ty); sp = P2.spell_of(t) if t else None
        cal.append(dict(off=off, sym=nm, t=t, st='nonrec' if sp is None else ('ok' if nm in sp else 'new')))
    out['callees'] = cal
    dl = []
    if os.environ.get('PROBE3_NODEF') or not (out['status'] in ('MATCH', 'RELOCATION_MATCH') and sel == 2 and not strong and out['nclass'] in ('AB', 'C', 'D')):   # the costly definer compiles only for rows still alive
        out['definers'] = None
        try: os.unlink(ob)
        except OSError: pass
        return out
    for D in sorted(P2.DEF.get(X, ())):
        if D in (Ta, B, Bp) or T3.par(D) in (T3.par(Ta), Bp): continue
        ho = P2.head_obj(D)
        if not ho: dl.append(dict(D=D, v='NOOBJ')); continue
        do = coff.Obj(ho); df = do.func(X)
        if not df: dl.append(dict(D=D, v='NODEF')); continue
        if df[0] != 2 and sel == 2: v = 'STRONG' if df[0] in (0, 1) else 'SEL%d' % df[0]
        else: v = 'SAME' if (df[1] == raw and df[2] == rels) else 'DIFF'
        dl.append(dict(D=D, v=v, ref=P2.referenced(do, X)))
    out['definers'] = dl
    try: os.unlink(ob)
    except OSError: pass
    return out
if __name__ == '__main__':
    only = set(sys.argv[3:]); done = set(json.loads(l)['T'] for l in open(sys.argv[2])) if os.path.exists(sys.argv[2]) else set()
    w = open(sys.argv[2], 'a')
    rows = [json.loads(l) for l in open(sys.argv[1])]
    t2 = {r['address']: r['verdict'] for r in csv.DictReader(open(S + '/auto1/work/tier2.tsv'), delimiter='\t')} if os.path.exists(S + '/auto1/work/tier2.tsv') else {}
    def pri(r):   # rows the generator cannot take first (they are what the thin form would add), tracker-moving name classes first
        nc = nameclass(r['T'], r['X']); v = t2.get(r['T'], 'fail')
        return ({'AB': 0, 'C': 2, 'D': 3}.get(nc, 5) + (1 if v in ('ready', 'ready_madeup', 'alias', 'standin') else 0), r['T'])
    for r in sorted(rows, key=pri):
        a = r['T']
        if (only and a not in only) or a in done: continue
        try: o = probe(a, r['B'], r['X'])
        except Exception as ex: o = dict(T=a, status='EXC', why=repr(ex)[:200])
        o['tinst_status'] = r.get('status'); w.write(json.dumps(o) + '\n'); w.flush()
        print(a, o.get('nclass'), o.get('status'), o.get('sel'), o.get('n_strong'), len(o.get('vft', [])), sum(1 for c in o.get('callees', []) if c['st'] == 'new'), [d['v'] for d in (o.get('definers') or [])][:12], flush=True)
