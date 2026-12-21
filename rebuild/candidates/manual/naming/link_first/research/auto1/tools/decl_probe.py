#!/usr/bin/env python3
"""decl_probe.py IN.tsv OUT.jsonl : dry run of the strong-copy declaration route (EXTRA_RULES "strong local copies" rule 1) and of a
move-body generator for SID rows, at AUTO1_ROOT, without touching the tree.
IN.tsv lines: target binder symbol bucket.
 decl: pl_decledit.edit() on the binder's own source (in memory), compile HEAD and edited binder with its catalog flags,
       decl_check.rest_equal(head, new, {symbol}) -> DECL_OK / DECL_REST_DIFF / DECL_SKIP:<reason> / DECL_COMPILE_FAIL.
 move (SID only, the copy is identical to retail at the target): new target source = the binder's declarations (tinst3.decls_only)
       + the binder's definition text of the symbol (autoport.find_def); compiled with the target's flags; graded against retail and
       compared with the binder's copy -> MOVE_MATCH / MOVE_RM / MOVE_DIFFER / MOVE_SRC_FAIL / MOVE_NOT_EMITTED."""
import sys, os, json, re
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import tinst3 as T3
LT = T3.ROOT + '/tools/decomp_pipeline/linux_lane/lane_tools'
sys.path.insert(0, LT + '/pipeline5'); sys.path.insert(0, LT + '/pipeline5/autoport'); sys.path.insert(0, LT + '/naming_batch')
import pl_decledit as PD, autoport as AP, decl_check as DC
coff = T3.coff
work = os.environ.get('AUTO1_WORK', T3.S + '/auto1/work/decl'); os.makedirs(work, exist_ok=True)
def decl(B, X):
    Bp = T3.par(B); p = T3.rowpath(Bp)
    t = open(p, encoding='utf-8', errors='replace', newline='').read()
    q = AP.parse_sym(X) if X.startswith('?') else None
    cls, name = (q['cls'].split('::')[-1], q['name']) if q else ('', re.sub(r'^[_@]|@\d+$', '', X))
    nt, kind = PD.edit(t, cls, name, len(q['params']) if q else None, False)
    if nt is None: return dict(decl='DECL_SKIP', why=kind)
    ho = T3.obj_of_row(Bp, work)
    if not ho: return dict(decl='DECL_HEAD_FAIL')
    no, out = T3.compile_src(nt, Bp, work, Bp + '.decl')
    if not no: return dict(decl='DECL_COMPILE_FAIL', why=' | '.join(l.split(': ', 1)[-1][:120] for l in out.splitlines() if 'error' in l)[:240])
    ok, why = DC.rest_equal(ho, no, {X})
    r = dict(decl='DECL_OK' if ok else 'DECL_REST_DIFF', why='' if ok else str(why)[:240], kind=kind)
    if not ok:   # per-function view: every function HEAD defines except X is byte- and relocation-identical in new; nothing new defined
        h, n = coff.Obj(ho), coff.Obj(no)
        hf = {s for s in h.defs if (h.defs[s][2] >> 4) == 2 and h.func(s)}; nf = {s for s in n.defs if (n.defs[s][2] >> 4) == 2 and n.func(s)}
        diff = [s for s in hf - {X} if s not in nf or h.func(s)[1:] != n.func(s)[1:] or h.func(s)[0] != n.func(s)[0]]
        r['fn_equal'] = not diff and not (nf - hf) and X not in nf
        r['fn_diff'] = (diff + sorted(nf - hf))[:3]
        r['text_copy'] = h.func(X)[0] == 0 if h.func(X) else None
    return r
def move(T, B, X):
    Bp = T3.par(B); p = T3.rowpath(Bp); t = open(p, encoding='utf-8', errors='replace').read()
    q = AP.parse_sym(X) if X.startswith('?') else None
    cls, name = (q['cls'].split('::')[-1], q['name']) if q else ('', re.sub(r'^[_@]|@\d+$', '', X))
    m = AP.mask(t)
    try: fd = AP.find_def(t, m, cls, name)
    except Exception: fd = None
    if not fd: return dict(move='MOVE_NODEF')
    st = fd['start']; rb = fd['body'][1]
    ls = t.rfind('\n', 0, st) + 1
    deftext = t[ls:rb + 1]
    dec = T3.decls_only(t)
    dec = '\n'.join(l for l in dec.split('\n') if not re.match(r'\s*#\s*pragma\s+optimize', l)) + '\n'
    hp = T3.rowpath(T); hs = open(hp, errors='replace').read() if hp and os.path.exists(hp) else ''
    if re.search(r'#\s*pragma\s+optimize\s*\(\s*"s"', hs): dec += '#pragma optimize("s", on)\n'
    src = dec + deftext + '\n'
    ob, out = T3.compile_src(src, T, work, T + '.move')
    if not ob: return dict(move='MOVE_SRC_FAIL', why=' | '.join(l.split(': ', 1)[-1][:120] for l in out.splitlines() if 'error' in l)[:240])
    o = coff.Obj(ob); f = o.func(X)
    if not f: return dict(move='MOVE_NOT_EMITTED')
    sel, raw, rels = f; n = len(raw); ret = T3.exe.read(int(T, 16), n)
    g = 'MOVE_MATCH' if raw == ret else ('MOVE_RM' if coff.mask(raw, rels) == coff.mask(ret, rels) else 'MOVE_DIFFER')
    bo = coff.Obj(T3.obj_of_row(Bp, work)); bf = bo.func(X)
    strong = [s for s in o.defs if o.func(s) and o.func(s)[0] in (0, 1) and (o.defs[s][2] >> 4) == 2 and s != X and '?A0x' not in s]
    return dict(move=g, sel=sel, ident_B=(bf is not None and bf[1] == raw and bf[2] == rels), strong_other=strong[:4], n=n)
if __name__ == '__main__':
    out = open(sys.argv[2], 'a'); seen = {}
    for l in open(sys.argv[1]):
        q = l.split()
        if len(q) < 4: continue
        T, B, X, bk = q[:4]
        r = dict(T=T, B=B, X=X, bucket=bk)
        try:
            if (B, X) not in seen: seen[(B, X)] = decl(B, X)
            r.update(seen[(B, X)])
            if bk == 'SID': r.update(move(T, B, X))
        except Exception as ex: r['exc'] = repr(ex)[:200]
        out.write(json.dumps(r) + '\n'); out.flush(); print(T, B, r.get('decl'), r.get('move', ''), r.get('why', '')[:100], flush=True)
