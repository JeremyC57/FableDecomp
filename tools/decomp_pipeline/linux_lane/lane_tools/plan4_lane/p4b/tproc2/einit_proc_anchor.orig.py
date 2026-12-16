#!/usr/bin/env python3
"""einit_proc_anchor.py KIT OUT : (P4B_TOOLS_PROC, PLAN4 ruling R10; kit/land_check.sh step 4p) apply a kit's EINIT_ANCHORS.tsv `P` lines
to rebuild/oracles/einit_anchors.tsv after measuring every line. Run from the tree root after steps 3 and 4 (the tables carry
TABLE_CHANGES and DESCRIPTIVE, and step 4 left each row's graded object at OUT/lv/<aa>/<bb>/<addr>/<addr>.obj).

A `P` line (`row  P  egor_object  X  fablewin_object  datum_symbol  row_sha1  basis`) says: this initializer row is the retail
`anonymous namespace'::`dynamic initializer for 'X'`, placed by order with its own name withheld (einit_proc/lines.py regenerates the
lines), and its static is datum_symbol with the per-TU hash stripped. naming_status then gives the datum agree_proc and closes the row and
its Option S thin thunk (R498-2). Each line is measured, never taken as asserted:
  1. naming_status.proc_anchor_line, the tracker's own line check: kind P; a landed row; datum_symbol a hash-stripped anonymous-namespace
     data symbol; its source name equals X; X in exactly one object in Ego_r and in FableWin, the line's objects, anonymous procs; same
     basename; row_sha1 recomputed now. The row must be a kit row or owner (OUT/rows.txt), so step 4 compiled it.
  2. the row's step-4 object defines `_$E1`; every data relocation of `_$E1` is datum_symbol modulo the hash, and each resolves (pk_all
     target_of over retail's bytes at the row) to one address, the datum; the object defines exactly one data symbol equal to datum_symbol
     modulo the hash. The `_$E1` relocation to `_$E2` gives the thunk address (printed).
  3. naming_status.proc_anchor_datum on the tables after step 3: the row binds exactly that datum, and every spelling there is
     datum_symbol modulo the hash (the stand-in spelling is gone).
  4. no descriptive_names.tsv line at the datum after step 3 (the kit retires it in DESCRIPTIVE.tsv, R10 (4)).
  5. add-only: a line for a row already in the oracle may only be identical (skipped) or a row_sha1 refresh for a row whose files the kit
     changes. Lines are never removed. A kit line of another kind stops (only `P` lines are measured here).
Any failure stops (exit 1). OUT/EINIT_PROC.txt lists every line and its result. Written before step 8, so EXPECTED_MOVES reads what the
landing commits (land_followon.sh runs this land_check.sh in the shared tree; fin.sh commits rebuild/)."""
import os, re, sys
KIT, OUT = sys.argv[1], sys.argv[2]
ROOT = os.getcwd(); TD = os.path.join(ROOT, 'tools', 'decomp_pipeline')
sys.path.insert(0, TD); sys.path.insert(0, os.path.join(TD, 'linux_lane', 'lane_tools', 'pk_all')); sys.dont_write_bytecode = True
import naming_status as NS
import pk_all as PK
kf = os.path.join(KIT, 'EINIT_ANCHORS.tsv')
if not os.path.exists(kf) or not [l for l in open(kf).read().splitlines()[1:] if l.strip()]:
    print('einit proc anchors: none'); sys.exit(0)
hx = lambda s: s.strip().lower().replace('0x', '').zfill(8)
orc_p = 'rebuild/oracles/einit_anchors.tsv'
orc = open(orc_p, encoding='utf-8').read().rstrip('\n').split('\n')
klines = open(kf, encoding='utf-8').read().rstrip('\n').split('\n')
if klines[0] != orc[0]: print('einit proc anchors: the kit file header is not the oracle header'); sys.exit(1)
ent = NS.landed_rows()
rows = set(open(os.path.join(OUT, 'rows.txt')).read().split()) if os.path.exists(os.path.join(OUT, 'rows.txt')) else set()
by = NS.table_spellings(open('rebuild/oracles/reloc_bindings.tsv', encoding='utf-8', errors='replace').read())
bound = {}
for t, sps in by.items():
    for s, callers in sps.items():
        if NS._DATA_SYM.match(s):
            for c in callers: bound.setdefault(c, set()).add(t)
descr = {}
for l in open('rebuild/oracles/descriptive_names.tsv', encoding='utf-8').read().splitlines()[1:]:
    q = l.split('\t')
    if len(q) > 1 and q[0].strip(): descr[hx(q[0])] = q[1].strip()
kfiles = set()
for l in open(os.path.join(KIT, 'FILES.tsv')).read().splitlines()[1:] if os.path.exists(os.path.join(KIT, 'FILES.tsv')) else []:
    q = l.split('\t')
    if q and q[0].startswith('rebuild/src/compiled/'): kfiles.add(q[0][len('rebuild/src/compiled/'):].lower())
have = {}
for i, l in enumerate(orc[1:], 1):
    q = l.split('\t')
    if q and q[0].strip(): have[hx(q[0])] = i
def closure(src, seen):
    if src.lower() in seen: return
    seen.add(src.lower())
    try: t = open(os.path.join('rebuild', 'src', 'compiled', src), encoding='utf-8', errors='replace').read()
    except OSError: return
    for inc in NS._COMPILED_INC.findall(re.sub(r'//[^\n]*', '', t)): closure(inc, seen)
res, bad, add, rep, same, seen_rows = [], [], [], {}, 0, set()
for l in klines[1:]:
    if not l.strip(): continue
    x = l.split('\t')
    a, X, ds, why0 = NS.proc_anchor_line(x, ent)
    why = [why0] if why0 else []
    if len(x) < 8: why.append('short line (8 columns)')
    if a in seen_rows: why.append('duplicate row in the kit')
    seen_rows.add(a)
    if a and a not in rows: why.append('not a kit row or owner')
    d = thunk = ''
    if not why0 and a in ent:
        # 2. the step-4 object
        o = os.path.join(OUT, 'lv', a[:2], a[2:4], a, a + '.obj')
        if not os.path.exists(o): why.append('no step-4 object ' + o)
        else:
            syms, secs, raw, relocs = PK.coff(o); fns = PK.functions(syms, secs)
            defs = sorted({s['name'] for s in syms.values() if s['sec'] > 0 and NS._DATA_SYM.match(s['name']) and NS.anon_strip(s['name']) == ds})
            if len(defs) != 1: why.append('the object defines %d data symbols equal to the datum symbol modulo the hash' % len(defs))
            if '_$E1' not in fns: why.append('the object defines no _$E1')
            else:
                sec, a0, a1, cls = fns['_$E1']; body = raw(sec)[a0:a1]; ret = PK.rd(int(a, 16), len(body))
                dr = [(off, n, ty) for off, n, ty in relocs(sec) if a0 <= off < a1 and NS._DATA_SYM.match(n)]
                if not dr: why.append('_$E1 has no data relocation')
                oth = sorted({n for off, n, ty in dr if NS.anon_strip(n) != ds})
                if oth: why.append('_$E1 relocates to other data: ' + ', '.join(oth)[:200])
                tg = {PK.target_of(ty, int(a, 16), off - a0, ret, body) for off, n, ty in dr if NS.anon_strip(n) == ds}
                if len(tg) != 1 or None in tg: why.append('_$E1 datum relocations resolve to ' + ','.join('?' if t is None else '%08x' % t for t in tg))
                else: d = '%08x' % tg.pop()
                th = {PK.target_of(ty, int(a, 16), off - a0, ret, body) for off, n, ty in relocs(sec) if a0 <= off < a1 and n == '_$E2'}
                thunk = ','.join('?' if t is None else '%08x' % t for t in th) or '-'
        # 3. the tables after step 3
        d2, w3 = NS.proc_anchor_datum(a, ds, by, bound.get(a, set()))
        if w3: why.append(w3)
        elif d and d2 != d: why.append('the table datum %s is not the relocation target %s' % (d2, d))
        # 4. the descriptive line is retired
        if d and d in descr: why.append('descriptive_names.tsv still has a line at the datum %s: %s' % (d, descr[d]))
    # 5. add-only
    line = '\t'.join(x[:8])
    if a in have:
        q = orc[have[a]].split('\t')
        if '\t'.join(q[:8]) == line: res.append((a, X, d, thunk, 'present (identical)')); same += 0 if why else 1; continue
        if q[:6] != x[:6]: why.append('the oracle has another line for this row')
        else:
            cl = set(); closure(ent[a]['Source'], cl)
            if not (cl & kfiles): why.append('refresh of a line whose row and included files the kit does not change')
            elif not why: rep[have[a]] = line
    elif not why: add.append(line)
    if why: res.append((a, X, d, thunk, 'STOP ' + '; '.join(why))); bad.append(a)
    elif a in have and have[a] in rep: res.append((a, X, d, thunk, 'refreshed (row_sha1)'))
    else: res.append((a, X, d, thunk, 'added'))
with open(os.path.join(OUT, 'EINIT_PROC.txt'), 'w') as f:
    f.write('row\tX\tdatum\tthunk\tresult\n')
    for r in res: f.write('\t'.join(r) + '\n')
if bad:
    print('einit proc anchors: %d lines fail the measurement (EINIT_PROC.txt): %s' % (len(set(bad)), ' '.join(sorted(set(bad)))))
    for r in res:
        if r[4].startswith('STOP'): print('  ' + '\t'.join(r)[:400])
    sys.exit(1)
for i, l in rep.items(): orc[i] = l
open(orc_p, 'w', encoding='utf-8').write('\n'.join(orc + add) + '\n')
print('einit proc anchors: %d added, %d refreshed, %d already present (measured: line check, _$E1 relocation to the datum, table '
      'spellings, descriptive line retired)' % (len(add), len(rep), same))
