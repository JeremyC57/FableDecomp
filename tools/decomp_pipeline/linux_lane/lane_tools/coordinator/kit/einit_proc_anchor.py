#!/usr/bin/env python3
"""einit_proc_anchor.py KIT OUT : (P4B_TOOLS_PROC, PLAN4 ruling R10; P4B_TOOLS_PROC2; kit/land_check.sh step 4p) apply a kit's
EINIT_ANCHORS.tsv `P` lines to rebuild/oracles/einit_anchors.tsv and its EINIT_THUNKS.tsv lines to rebuild/oracles/einit_thunks.tsv, after
measuring every line. Run from the tree root after steps 3 and 4 (the tables carry TABLE_CHANGES and DESCRIPTIVE, and step 4 left each
row's graded object at OUT/lv/<aa>/<bb>/<addr>/<addr>.obj). Both files are measured in full first; the oracles are written only when no
line of either file fails, so a landing never appends half a kit.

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

(P4B_TOOLS_PROC2) An EINIT_THUNKS.tsv line (the oracle's columns, `row  thunk  row_sha1  note`) says: the Option S thin row at `thunk` is
the `_$E2` atexit thunk of the P-anchored initializer `row`. reloc_bindings keeps one spelling per (symbol modulo the hash, target), so
the thin thunk's own spelling of the static (its own ?A0x hash) cannot get a table line beside the initializer's (apply_table: `dup`);
naming_status closes such a thunk through einit_thunks (`anch_th`, R505-6, with the P4B_TOOLS_PROC owner rule: the owner's datum must be
agree_proc). Each line is measured:
  T1. the row is P-anchored: a P line of this kit that passed above, or a P line already in the oracle that passes
      naming_status.proc_anchor_line and proc_anchor_datum now (the checks the tracker applies before it honours anch_th);
  T2. the row is a kit row or owner (OUT/rows.txt) and its step-4 object's `_$E1` has exactly one relocation target for `_$E2`, resolved
      over retail's bytes at the row (pk_all target_of), and it is the line's thunk;
  T3. the thunk is a kit row other than the row (OUT/rows.txt, a ROWS.txt or OWNERS.tsv row, whose source the kit's FILES.tsv stages:
      the kit makes it the thin row), OPTION_S.tsv names the row as its parent, its source is one
      `#include "../src/compiled/<the row's Source>"` and nothing else (comments aside: the tracker's thin-thunk form), and its own
      step-4 object defines `_$E2`;
  T4. row_sha1 is naming_status.row_sha1 of the initializer row now (the tracker ignores a line whose hash no longer matches);
  T5. add-only, keyed on the row and on the thunk against every oracle line (NF502 / NF503 ones included): an identical line is skipped;
      the same (row, thunk) with a new row_sha1 is a refresh, allowed only for a row whose files the kit changes (the rule step 4p and
      step 4w apply); any other line for that row or that thunk stops (a rewrite); a row or thunk twice in the kit stops.
Any failure stops (exit 1). OUT/EINIT_PROC.txt and OUT/EINIT_THUNKS.txt list every line and its result. Written before step 8, so
EXPECTED_MOVES reads what the landing commits (land_followon.sh runs this land_check.sh in the shared tree; fin.sh commits rebuild/)."""
import os, re, sys
KIT, OUT = sys.argv[1], sys.argv[2]
ROOT = os.getcwd(); TD = os.path.join(ROOT, 'tools', 'decomp_pipeline')
sys.path.insert(0, TD); sys.path.insert(0, os.path.join(TD, 'linux_lane', 'lane_tools', 'pk_all')); sys.dont_write_bytecode = True
def kit_lines(fn):
    p = os.path.join(KIT, fn)
    if not os.path.exists(p): return None
    t = open(p, encoding='utf-8').read().rstrip('\n').split('\n')
    return t if [l for l in t[1:] if l.strip()] else None
klines, tlines = kit_lines('EINIT_ANCHORS.tsv'), kit_lines('EINIT_THUNKS.tsv')
if not klines and not tlines:
    print('einit proc anchors: none; einit thunks: none'); sys.exit(0)
import naming_status as NS
import pk_all as PK
hx = lambda s: s.strip().lower().replace('0x', '').zfill(8)
orc_p, orc_tp = 'rebuild/oracles/einit_anchors.tsv', 'rebuild/oracles/einit_thunks.tsv'
orc = open(orc_p, encoding='utf-8').read().rstrip('\n').split('\n')
orc_t = open(orc_tp, encoding='utf-8').read().rstrip('\n').split('\n')
if klines and klines[0] != orc[0]: print('einit proc anchors: the kit file header is not the oracle header'); sys.exit(1)
if tlines and tlines[0] != orc_t[0]: print('einit thunks: the kit file EINIT_THUNKS.tsv header is not the oracle header (%s)' % orc_t[0].replace('\t', ' ')); sys.exit(1)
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
opt = {}
if os.path.exists(os.path.join(KIT, 'OPTION_S.tsv')):
    for l in open(os.path.join(KIT, 'OPTION_S.tsv')).read().splitlines()[1:]:
        q = l.split('\t')
        if len(q) > 1 and q[0].strip(): opt[hx(q[0])] = hx(q[1])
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
def objpath(a): return os.path.join(OUT, 'lv', a[:2], a[2:4], a, a + '.obj')
def e1_thunks(a):
    """the retail targets of the `_$E1` relocations to `_$E2` in row a's step-4 object: (set of targets or None, reason)"""
    o = objpath(a)
    if not os.path.exists(o): return None, 'no step-4 object ' + o
    syms, secs, raw, relocs = PK.coff(o); fns = PK.functions(syms, secs)
    if '_$E1' not in fns: return None, 'the object defines no _$E1'
    sec, a0, a1, cls = fns['_$E1']; body = raw(sec)[a0:a1]; ret = PK.rd(int(a, 16), len(body))
    return {PK.target_of(ty, int(a, 16), off - a0, ret, body) for off, n, ty in relocs(sec) if a0 <= off < a1 and n == '_$E2'}, ''
res, bad, add, rep, same, seen_rows = [], [], [], {}, 0, set()
p_ok = set()
for l in (klines or [''])[1:]:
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
        o = objpath(a)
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
        if '\t'.join(q[:8]) == line: res.append((a, X, d, thunk, 'present (identical)')); same += 0 if why else 1; p_ok.add(a) if not why else None; continue
        if q[:6] != x[:6]: why.append('the oracle has another line for this row')
        else:
            cl = set(); closure(ent[a]['Source'], cl)
            if not (cl & kfiles): why.append('refresh of a line whose row and included files the kit does not change')
            elif not why: rep[have[a]] = line
    elif not why: add.append(line)
    if why: res.append((a, X, d, thunk, 'STOP ' + '; '.join(why))); bad.append(a)
    elif a in have and have[a] in rep: res.append((a, X, d, thunk, 'refreshed (row_sha1)')); p_ok.add(a)
    else: res.append((a, X, d, thunk, 'added')); p_ok.add(a)
kit_p = {hx(l.split('\t')[0]) for l in (klines or [''])[1:] if l.strip()}
# (P4B_TOOLS_PROC2) the thin thunks of P-anchored initializers
tres, tbad, tadd, trep, tsame = [], [], [], {}, 0
if tlines:
    t_row, t_th = {}, {}
    for i, l in enumerate(orc_t[1:], 1):
        q = l.split('\t')
        if len(q) > 2 and q[0].strip():
            t_row.setdefault(hx(q[0]), i); t_th.setdefault(hx(q[1]), i)
    orc_p_lines = {}
    for l in orc[1:]:
        q = l.split('\t')
        if len(q) > 6 and q[1].strip() == 'P': orc_p_lines[hx(q[0])] = q
    seen_r, seen_t = set(), set()
    for l in tlines[1:]:
        if not l.strip(): continue
        x = l.split('\t')
        why = []
        if len(x) < 4: why.append('short line (4 columns: row thunk row_sha1 note)'); x = (x + ['', '', '', ''])[:4]
        a, th, h, note = hx(x[0]), hx(x[1]), x[2].strip(), x[3].strip()
        if a in seen_r: why.append('duplicate row in the kit')
        if th in seen_t: why.append('duplicate thunk in the kit')
        seen_r.add(a); seen_t.add(th)
        # T1. P-anchored
        if a in kit_p:
            if a not in p_ok: why.append('its kit P line fails (EINIT_PROC.txt)')
        elif a in orc_p_lines:
            r1, X1, ds1, w1 = NS.proc_anchor_line(orc_p_lines[a], ent)
            if w1: why.append('not P-anchored: its oracle P line fails now (%s)' % w1)
            else:
                d1, w1b = NS.proc_anchor_datum(a, ds1, by, bound.get(a, set()))
                if w1b: why.append('not P-anchored: its oracle P line datum check fails now (%s)' % w1b)
        else: why.append('not P-anchored: no P line for the row in the kit or in rebuild/oracles/einit_anchors.tsv')
        # T2. the initializer's `_$E1` -> `_$E2` relocation
        if a not in rows: why.append('the initializer is not a kit row or owner (no step-4 object)')
        else:
            tg, w2 = e1_thunks(a)
            if w2: why.append(w2)
            elif len(tg) != 1 or None in tg: why.append('_$E1 relocations to _$E2 resolve to ' + (','.join('?' if t is None else '%08x' % t for t in tg) or 'nothing'))
            else:
                t0 = '%08x' % next(iter(tg))
                if t0 != th: why.append("the initializer's _$E1 relocation to _$E2 resolves to %s, not the line's thunk %s" % (t0, th))
        # T3. the thunk: a kit row, an Option S thin row of the initializer, its own `_$E2`
        if th == a: why.append('the thunk is the initializer row')
        if th not in ent: why.append('the thunk is not a catalog row')
        elif th not in rows or ent[th]['Source'].lower() not in kfiles: why.append('the thunk is not a kit row (rows.txt, and its source staged in FILES.tsv)')
        if opt.get(th) != a: why.append('OPTION_S.tsv does not name the initializer as the thunk\'s parent (%s)' % (opt.get(th) or 'no line'))
        if th in ent and a in ent:
            try: tt = open(os.path.join('rebuild', 'src', 'compiled', ent[th]['Source']), encoding='utf-8', errors='replace').read()
            except OSError: tt = ''
            code = [y.strip() for y in re.sub(r'//[^\n]*', '', tt).splitlines() if y.strip()]
            inc = NS._COMPILED_INC.findall(re.sub(r'//[^\n]*', '', tt))
            if not (len(code) == 1 and inc == [ent[a]['Source']]):
                why.append("the thunk's source is not one #include of the initializer's file and nothing else (includes: %s; %d code lines)" % (', '.join(inc) or 'none', len(code)))
            o = objpath(th)
            if not os.path.exists(o): why.append('no step-4 object for the thunk ' + o)
            elif '_$E2' not in PK.functions(*PK.coff(o)[:2]): why.append("the thunk's step-4 object defines no _$E2")
        # T4. row_sha1 of the initializer now
        hh = NS.row_sha1(ent[a]['Source']) if a in ent else ''
        if not hh or hh != h: why.append('row_sha1 %s != the initializer\'s now (%s)' % (h[:12], hh[:12]))
        # T5. add-only, keyed on the row and on the thunk
        line = '\t'.join([a, th, h, note])
        ex = sorted({i for i in (t_row.get(a), t_th.get(th)) if i})
        if ex:
            q = orc_t[ex[0]].split('\t'); q = (q + ['', '', '', ''])[:4]
            if len(ex) > 1 or (hx(q[0]), hx(q[1])) != (a, th): why.append('rewrite: the oracle already has %s' % ' | '.join(orc_t[i].replace('\t', ' ')[:120] for i in ex))
            elif q[2].strip() == h and q[3].strip() == note:
                if not why: tres.append((a, th, h[:12], 'present (identical)')); tsame += 1; continue
            elif q[2].strip() == h: why.append('rewrite: the oracle line has another note: ' + q[3].strip()[:120])
            else:
                cl = set(); closure(ent[a]['Source'], cl) if a in ent else None
                if not (cl & kfiles): why.append('refresh of a line whose initializer and included files the kit does not change')
                elif not why: trep[ex[0]] = line
        elif not why: tadd.append(line)
        if why: tres.append((a, th, h[:12], 'STOP ' + '; '.join(why))); tbad.append(a)
        elif ex: tres.append((a, th, h[:12], 'refreshed (row_sha1)'))
        else: tres.append((a, th, h[:12], 'added'))
with open(os.path.join(OUT, 'EINIT_PROC.txt'), 'w') as f:
    f.write('row\tX\tdatum\tthunk\tresult\n')
    for r in res: f.write('\t'.join(r) + '\n')
with open(os.path.join(OUT, 'EINIT_THUNKS.txt'), 'w') as f:
    f.write('row\tthunk\trow_sha1\tresult\n')
    for r in tres: f.write('\t'.join(r) + '\n')
if bad:
    print('einit proc anchors: %d lines fail the measurement (EINIT_PROC.txt): %s' % (len(set(bad)), ' '.join(sorted(set(bad)))))
    for r in res:
        if r[4].startswith('STOP'): print('  ' + '\t'.join(r)[:400])
if tbad:
    print('einit thunks: %d lines fail the measurement (EINIT_THUNKS.txt): %s' % (len(set(tbad)), ' '.join(sorted(set(tbad)))))
    for r in tres:
        if r[3].startswith('STOP'): print('  ' + '\t'.join(r)[:400])
if bad or tbad:
    print('nothing written (both oracles unchanged)'); sys.exit(1)
if klines:
    for i, l in rep.items(): orc[i] = l
    open(orc_p, 'w', encoding='utf-8').write('\n'.join(orc + add) + '\n')
    print('einit proc anchors: %d added, %d refreshed, %d already present (measured: line check, _$E1 relocation to the datum, table '
          'spellings, descriptive line retired)' % (len(add), len(rep), same))
else: print('einit proc anchors: none')
if tlines:
    for i, l in trep.items(): orc_t[i] = l
    open(orc_tp, 'w', encoding='utf-8').write('\n'.join(orc_t + tadd) + '\n')
    print('einit thunks: %d added, %d refreshed, %d already present (measured: P-anchored initializer, its _$E1 relocation to _$E2 = the '
          'thunk, Option S thin kit row including the initializer, row_sha1)' % (len(tadd), len(trep), tsame))
else: print('einit thunks: none')
