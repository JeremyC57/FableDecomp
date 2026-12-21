#!/usr/bin/env python3
"""sid_thin_probe.py IN.tsv OUT.jsonl : dry run of the THIN-HOME form for SID rows (the binder carries a STRONG copy identical to retail
at the target): the existing rule-3 in-place route (pl_hthin.py edit `inline`): the binder's own definition gets `inline`, so its unit
emits the function pick-any, and the target becomes an Option S thin row of that binder. Compile level only (no tree edit):
  edit    pl_hthin.copy_edit(..., 'inline') on the binder text in memory            -> SKIP:<reason> when it refuses
  copy    the edited binder compiled with its own flags: X is now pick-any, same bytes and relocations as its HEAD strong copy,
          and every other function of the object is unchanged (the --hthin proof's "rest of object equal except the symbol")
  home    the edited binder compiled with the TARGET's flags: X pick-any, MATCH / RELOCATION_MATCH against retail at the target;
          strong functions the unit defines besides the binder's own leaf (the proof refuses an inherited strong definition)
IN.tsv lines: target binder symbol bucket (bucket SID only)."""
import sys, os, re, json, struct
sys.dont_write_bytecode = True
S = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
sys.path.insert(0, S + '/auto1/tools')
import probe2 as P2
T3 = P2.T3; coff = P2.coff; rec = T3.rec
LT = '/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools'
sys.path.insert(0, LT + '/pipeline5'); sys.path.insert(0, LT + '/pipeline5/autoport'); sys.path.insert(0, LT + '/naming_batch')
import pl_hthin as PH, autoport as AP
def funcs(o):
    return {s: o.func(s) for s, (sec, val, typ) in o.defs.items() if (typ >> 4) == 2}
def probe(Ta, B, X):
    out = dict(T=Ta, B=B, X=X); Bp = T3.par(B); p = T3.rowpath(Bp)
    if T3.par(Ta) == Bp: out['res'] = 'ALREADY_THIN'; return out
    t = open(p, encoding='utf-8', errors='replace', newline='').read()
    q = AP.parse_sym(X) if X.startswith('?') else None
    cls, name = (q['cls'].split('::')[-1], q['name']) if q else ('', re.sub(r'^[_@]|@\d+$', '', X))
    nt, why = PH.copy_edit(t, cls, name, 'inline', len(q['params']) if q else None)
    if nt is None: out['res'] = 'SKIP'; out['why'] = why; return out
    ho = P2.head_obj(Bp)
    if not ho: out['res'] = 'HEAD_FAIL'; return out
    no = P2.cc(nt, Bp, Bp + '.inl', 300)
    if not no: out['res'] = 'COMPILE_FAIL'; return out
    H, N = coff.Obj(ho), coff.Obj(no); hf, nf = funcs(H), funcs(N)
    if X not in nf or nf[X] is None: out['res'] = 'COPY_GONE'; os.unlink(no); return out
    out['copy_sel'] = nf[X][0]
    same_x = X in hf and hf[X] and hf[X][1] == nf[X][1] and hf[X][2] == nf[X][2]
    diff = sorted(s for s in hf if s != X and '?A0x' not in s and (s not in nf or hf[s] != nf[s]))
    newd = sorted(s for s in nf if s not in hf and '?A0x' not in s)
    out['copy_ok'] = bool(same_x and nf[X][0] == 2 and not diff and not newd); out['rest_diff'] = diff[:3]; out['new_defs'] = newd[:3]
    os.unlink(no)
    th = P2.cc(nt, Ta, Ta + '.sidthin', 300)
    if not th: out['res'] = 'HOME_COMPILE_FAIL'; return out
    O = coff.Obj(th); fx = O.func(X)
    if not fx: out['res'] = 'HOME_NOT_EMITTED'; os.unlink(th); return out
    sel, raw, rels = fx; ret = T3.exe.read(int(Ta, 16), len(raw))
    out['home'] = 'MATCH' if raw == ret else ('RELOCATION_MATCH' if coff.mask(raw, rels) == coff.mask(ret, rels) else 'DIFFER'); out['home_sel'] = sel
    bself = rec.get(Bp, {}).get('self', ''); tself = rec.get(Ta, {}).get('self', '')
    strong = [s for s, f in funcs(O).items() if f and f[0] in (0, 1) and s not in (bself, tself, X) and '?A0x' not in s]
    out['n_strong'] = len(strong); out['strong'] = strong[:4]; out['vft'] = [s for s in O.defs if s.startswith('??_7')][:4]
    os.unlink(th)
    out['res'] = 'OK' if (out['copy_ok'] and out['home'] in ('MATCH', 'RELOCATION_MATCH') and sel == 2 and not strong) else 'FAIL'
    return out
if __name__ == '__main__':
    done = set((json.loads(l)['T'], json.loads(l)['B']) for l in open(sys.argv[2])) if os.path.exists(sys.argv[2]) else set()
    w = open(sys.argv[2], 'a')
    for l in open(sys.argv[1]):
        q = l.rstrip('\n').split('\t')
        if len(q) < 4 or q[3] != 'SID' or (q[0], q[1]) in done: continue
        try: o = probe(q[0], q[1], q[2])
        except Exception as ex: o = dict(T=q[0], B=q[1], X=q[2], res='EXC', why=repr(ex)[:200])
        w.write(json.dumps(o) + '\n'); w.flush(); print(o['T'], o['B'], o['res'], o.get('why', ''), o.get('copy_ok'), o.get('home'), o.get('n_strong'), flush=True)
