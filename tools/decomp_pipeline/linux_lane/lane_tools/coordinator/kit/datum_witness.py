#!/usr/bin/env python3
"""datum_witness.py KIT OUT : (P4B_TOOLS_DW, PLAN4 ruling R1b; kit/land_check.sh step 4w) apply a kit's DATUM_WITNESSES.tsv to
rebuild/oracles/datum_witnesses.tsv after measuring every line. Run from the tree root after steps 3 and 4 (the tables carry TABLE_CHANGES,
and step 4 left each row's graded object at OUT/lv/<aa>/<bb>/<addr>/<addr>.obj).

DATUM_WITNESSES.tsv has the oracle's own columns, `row  datum_target  symbol  row_sha1  note`. naming_status (R498-2 / R501-1) reads a line as
"this row's compiled leaf binds this datum": reloc_bindings keeps one witness per (symbol, target), so a thin atexit-thunk row whose datum is
witnessed by its initializer shows no datum without it, and its `_$E2` stays open. A line is a claim about an object, so each is measured:
  1. the row is a kit row or owner (OUT/rows.txt); it is an Option S thin row (the kit's OPTION_S.tsv names its parent) whose source
     #includes the parent's file; naming_status.row_sha1 over the row's file plus its included files, recomputed here, equals the line's;
  2. the row's own step-4 object defines `_$E2`, and that function has a relocation to `symbol` whose retail target (reloc_identity's
     formula, pk_all.target_of, over retail's bytes at the row's address) is datum_target;
  3. `symbol` is the table's name at datum_target after TABLE_CHANGES: every rebuild/oracles/reloc_bindings.tsv line at that target spells it;
  4. add-only: a line with the same (row, datum_target) already in the oracle may only be a refresh (same symbol, a new row_sha1), and only
     when the kit's FILES.tsv changes the row's file or a file it includes; an identical line is skipped and counted. Lines are never removed.
Any failure stops (exit 1). OUT/DATUM_WITNESS.txt lists every line and its result. The lines are written before step 8, so the tracker
moves the gate reads are the ones the landing commits: land_followon.sh runs this same land_check.sh in the shared tree and fin.sh commits
rebuild/ (rebuild/oracles included), exactly as for TABLE_CHANGES and T3_ADD."""
import csv, os, re, sys
KIT, OUT = sys.argv[1], sys.argv[2]
ROOT = os.getcwd(); TD = os.path.join(ROOT, 'tools', 'decomp_pipeline')
sys.path.insert(0, TD); sys.path.insert(0, os.path.join(TD, 'linux_lane', 'lane_tools', 'pk_all')); sys.dont_write_bytecode = True
import naming_status as NS
import pk_all as P
kf = os.path.join(KIT, 'DATUM_WITNESSES.tsv')
if not os.path.exists(kf) or not [l for l in open(kf).read().splitlines()[1:] if l.strip()]:
    print('datum witnesses: none'); sys.exit(0)
hx = lambda s: s.strip().lower().replace('0x', '').zfill(8)
ps = open('rebuild/build_candidates.ps1', encoding='utf-8-sig').read(); cat = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if 'Address' in kv: cat[kv['Address'].lower()] = kv
rows = set(open(os.path.join(OUT, 'rows.txt')).read().split()) if os.path.exists(os.path.join(OUT, 'rows.txt')) else set()
opt = {}
op = os.path.join(KIT, 'OPTION_S.tsv')
if os.path.exists(op):
    for l in open(op).read().splitlines()[1:]:
        q = l.split('\t')
        if len(q) > 1 and q[0].strip(): opt[hx(q[0])] = hx(q[1])
kfiles = set()
for l in open(os.path.join(KIT, 'FILES.tsv')).read().splitlines()[1:]:
    q = l.split('\t')
    if q and q[0].startswith('rebuild/src/compiled/'): kfiles.add(q[0][len('rebuild/src/compiled/'):].lower())
tab = {}
for l in open('rebuild/oracles/reloc_bindings.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]:
    q = l.split('\t')
    if len(q) > 2: tab.setdefault(q[1].lower(), set()).add(q[0])
orc_p = 'rebuild/oracles/datum_witnesses.tsv'
orc = open(orc_p, encoding='utf-8').read().rstrip('\n').split('\n')
have = {}
for i, l in enumerate(orc[1:], 1):
    q = l.split('\t')
    if len(q) > 3 and q[0].strip(): have[(hx(q[0]), hx(q[1]))] = i
def closure(src, seen):
    if src.lower() in seen: return
    seen.add(src.lower())
    try: t = open(os.path.join('rebuild', 'src', 'compiled', src), encoding='utf-8', errors='replace').read()
    except OSError: return
    for inc in NS._COMPILED_INC.findall(re.sub(r'//[^\n]*', '', t)): closure(inc, seen)
res, bad, add, rep, same = [], [], [], {}, 0
seen_keys = set()
for r in csv.DictReader(open(kf, encoding='utf-8'), delimiter='\t', quoting=csv.QUOTE_NONE):
    a, d, s, h, note = hx(r['row']), hx(r['datum_target']), r['symbol'].strip(), r['row_sha1'].strip(), (r.get('note') or '').strip()
    why = []
    if (a, d) in seen_keys: why.append('duplicate line in the kit')
    seen_keys.add((a, d))
    # 1. kit row, Option S thin row of its parent, the recomputed hash
    if a not in rows: why.append('not a kit row or owner')
    if a not in cat: why.append('not a catalog row'); res.append((a, d, s, 'STOP ' + '; '.join(why))); bad.append(a); continue
    src = cat[a]['Source']; par = opt.get(a)
    if not par: why.append('no OPTION_S.tsv line (the row must be an Option S thin row)')
    elif par not in cat: why.append(f'OPTION_S parent {par} is not a catalog row')
    else:
        t = open(os.path.join('rebuild', 'src', 'compiled', src), encoding='utf-8', errors='replace').read()
        if cat[par]['Source'] not in NS._COMPILED_INC.findall(re.sub(r'//[^\n]*', '', t)): why.append(f"the row does not #include its parent {par}'s file")
    hh = NS.row_sha1(src)
    if hh != h: why.append(f'row_sha1 {h[:12]} != recomputed {hh[:12]}')
    # 2. the step-4 object: _$E2 relocates to the symbol, which resolves to datum_target in retail's bytes
    o = os.path.join(OUT, 'lv', a[:2], a[2:4], a, a + '.obj')
    if not os.path.exists(o): why.append('no step-4 object ' + o)
    else:
        syms, secs, raw, relocs = P.coff(o); fns = P.functions(syms, secs)
        if '_$E2' not in fns: why.append('the object defines no _$E2')
        else:
            sec, a0, a1, cls = fns['_$E2']; body = raw(sec)[a0:a1]; ret = P.rd(int(a, 16), len(body))
            tg = [P.target_of(ty, int(a, 16), off - a0, ret, body) for off, n, ty in relocs(sec) if a0 <= off < a1 and n == s]
            if not tg: why.append('_$E2 has no relocation to the symbol')
            elif any(x is None or f'{x:08x}' != d for x in tg): why.append('_$E2 relocation resolves to ' + ','.join('?' if x is None else f'{x:08x}' for x in tg))
    # 3. the table's name at the target
    at = tab.get(d, set())
    if at != {s}: why.append('reloc_bindings at the target spells ' + (', '.join(sorted(at)) or 'nothing'))
    # 4. add-only (a refresh only for a row or included file the kit changes)
    line = '\t'.join([a, d, s, h, note])
    if (a, d) in have:
        q = orc[have[(a, d)]].split('\t')
        if q[2] == s and q[3] == h: res.append((a, d, s, 'present (identical)')); same += 1 if not why else 0
        elif q[2] != s: why.append('the oracle has another symbol for this (row, target): ' + q[2])
        else:
            cl = set(); closure(src, cl)
            if not (cl & kfiles): why.append('refresh of a line whose row and included files the kit does not change')
            elif not why: rep[have[(a, d)]] = line
    elif not why: add.append(line)
    if why: res.append((a, d, s, 'STOP ' + '; '.join(why))); bad.append(a)
    elif (a, d) not in have: res.append((a, d, s, 'added'))
    elif have[(a, d)] in rep: res.append((a, d, s, 'refreshed (row_sha1)'))
with open(os.path.join(OUT, 'DATUM_WITNESS.txt'), 'w') as f:
    for x in res: f.write('\t'.join(x) + '\n')
if bad:
    print('datum witnesses: %d lines fail the measurement (DATUM_WITNESS.txt): %s' % (len(set(bad)), ' '.join(sorted(set(bad)))))
    for x in res:
        if x[3].startswith('STOP'): print('  ' + '\t'.join(x)[:300])
    sys.exit(1)
for i, l in rep.items(): orc[i] = l
open(orc_p, 'w', encoding='utf-8').write('\n'.join(orc + add) + '\n')
print('datum witnesses: %d added, %d refreshed, %d already present (measured: thin row + hash, _$E2 relocation to the datum, table name)' % (len(add), len(rep), same))
