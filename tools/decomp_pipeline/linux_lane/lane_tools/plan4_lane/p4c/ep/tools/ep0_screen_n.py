#!/usr/bin/env python3
# ep0_screen.py POOL.tsv OUTDIR : P4B_EP0 no-build screen (no gate, no tree edit). Run from a worktree root with FABLE_ROOT = that root.
# Per pool (1) datum: compile the landed initializer row once with its own catalog flags (per-entry parser, orphan_check / census drv
# style; cc.py = the grader's compile), find the `_$E2` the TU emits, and grade it against retail at the thunk address:
#   - length: the `_$E2` body length v the thunk row's catalog length;
#   - bytes with relocation fields masked (pk_all's compare);
#   - relocation-aware: each relocation's retail target (reloc_identity's formula, pk_all.target_of) must be an address the tables
#     (reloc_bindings + self_symbols) bind to that symbol; a symbol with no table address is reported `unbound`;
#   - the initializer's own leaf `_$E1` grades through reloc_identity.check and must map `_$E2` to the thunk address (source a).
# Verdict EQ / NEQ / missing, with the cause. Objects are deleted once read.
import os, sys, re, subprocess, json, collections
R = os.getcwd(); os.environ.setdefault('FABLE_ROOT', R)
LT = 'tools/decomp_pipeline/linux_lane/lane_tools'
sys.path.insert(0, os.path.join(R, LT, 'pk_all')); sys.dont_write_bytecode = True
import pk_all as P
pool, OD = sys.argv[1], sys.argv[2]; os.makedirs(OD + '/obj', exist_ok=True)
ps = open('rebuild/build_candidates.ps1', encoding='utf-8-sig').read(); ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if 'Address' in kv: ent[kv['Address'].lower()] = kv
btab, ctab, cat = P.tables()
def flags(a): return [f for f in ent[a].get('CompilerFlags', '').split() if f not in ('/O2', '/Oy', '/W3')]
def compile_row(a):
    o = f'{OD}/obj/{a}.obj'
    r = subprocess.run([sys.executable, '-I', os.path.join(LT, 'c32x', 'fx', 'cc.py'), 'rebuild/src/compiled/' + ent[a]['Source'], o] + flags(a),
                       capture_output=True, text=True)
    return o if r.returncode == 0 and os.path.exists(o) else None
out = open(f'{OD}/SCREEN.tsv', 'w')
out.write('datum\tinitializer_row\tthunk_address\tverdict\tcause\tdetail\n')
for l in open(pool):
    q = l.rstrip('\n').split('\t'); datum, ini, thk = q[0], q[4].strip(), q[5].strip()
    det = {}
    if not thk:
        out.write(f'{datum}\t{ini}\t-\tmissing\tno stand-in thunk row in the table (no split_unknown _$E row)\t-\n'); continue
    if ini not in ent:
        out.write(f'{datum}\t{ini}\t{thk}\tmissing\tinitializer row not in the catalog\t-\n'); continue
    o = compile_row(ini)
    if not o:
        out.write(f'{datum}\t{ini}\t{thk}\tmissing\tinitializer row does not compile\t-\n'); continue
    syms, secs, raw, relocs = P.coff(o); fns = P.functions(syms, secs)
    e2 = [s for s in fns if s == os.environ.get('EPN','_$E2')]
    det['flags'] = ' '.join(flags(ini)) or '-'
    det['e_syms'] = sorted(s for s in fns if s.startswith('_$E'))
    if not e2:
        out.write(f'{datum}\t{ini}\t{thk}\tmissing\tthe initializer TU emits no _$E2\t{json.dumps(det)}\n'); os.remove(o); continue
    sec, a0, a1, cls = fns[os.environ.get('EPN','_$E2')]; body = raw(sec)[a0:a1]; t = int(thk, 16)
    n = cat.get(thk); det['e2_len'] = len(body); det['thunk_len'] = n
    # source a: the initializer's leaf (_$E1) graded by reloc_identity maps _$E2
    try:
        import io, contextlib
        with contextlib.redirect_stderr(io.StringIO()):
            lb, _, ls = P.V.obj_text(o, "_$E1")
        hard, warn, pairs = P.R.check(R, P.V.OBJDUMP, o, ls, ini, P.rd(int(ini, 16), cat.get(ini) or len(lb)), built=lb)
        m = sorted({f'{tt:08x}' for off, k, s, tt in pairs if s == os.environ.get('EPN','_$E2')})
        det['leaf'] = ls; det['e1_maps_e2_to'] = m; det['e1_hard'] = hard[:3]
    except Exception as ex:
        det['leaf_err'] = f'{type(ex).__name__}: {ex}'[:200]; m = []
    causes = []
    if n is None: causes.append('thunk address not a landed catalog row (no length)')
    elif n != len(body):
        # trailing padding in a shared .text section: compare on the retail length when the extra bytes are int3/nop padding
        if len(body) > n and set(body[n:]) <= {0xCC, 0x90}: det['trimmed'] = len(body) - n; body = body[:n]
        else: causes.append(f'length {len(body)} v retail {n}')
    if m and m != [thk]: causes.append('_$E1 maps _$E2 to ' + ','.join(m))
    if not m: causes.append('_$E1 leaf mapping of _$E2 unavailable')
    if not causes:
        r = P.rd(t, len(body)); rels = [(off - a0, nm, ty) for off, nm, ty in relocs(sec) if a0 <= off < a0 + len(body)]
        if P.V.mask(r, [x[0] for x in rels]) != P.V.mask(body, [x[0] for x in rels]): causes.append('bytes differ (relocation fields masked)')
        else:
            rl = []
            for off, nm, ty in rels:
                tt = P.target_of(ty, t, off, r, body); want = btab.get(nm, set()) | ctab.get(nm, set())
                st = 'ok' if tt in want else ('unbound' if not want else 'WRONG')
                rl.append(f'{nm}->{tt:08x}:{st}' if tt is not None else f'{nm}->?:noread')
                if st == 'WRONG': causes.append(f'relocation {nm} reaches {tt:08x}, tables bind ' + ','.join(f'{x:08x}' for x in sorted(want)))
                if st == 'unbound': det.setdefault('unbound', []).append(nm)
            det['relocs'] = rl
    v = 'EQ' if not causes else 'NEQ'
    cause = '; '.join(causes) if causes else ('bytes and relocation targets equal' + (' (a relocation symbol has no table address: ' + ','.join(det['unbound']) + ')' if det.get('unbound') else ''))
    out.write(f'{datum}\t{ini}\t{thk}\t{v}\t{cause}\t{json.dumps(det)}\n'); out.flush()
    os.remove(o)
