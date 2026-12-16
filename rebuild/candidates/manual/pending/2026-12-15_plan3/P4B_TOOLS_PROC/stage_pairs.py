#!/usr/bin/env python3
"""stage_pairs.py EINIT_ANCHORS.tsv P3_IDENTITY.tsv OBJDIR : the measurement fixture for P4B_TOOLS_PROC's third dump diff (NOT a landing
path; the pair kit that lands the lines is gated on its own). Run from a clean worktree root; it edits that tree in place (the caller
resets it). Per line, the state the pair kit (step 2) produces:
  - the stand-in thunk row becomes an Option S thin row of the initializer (`// Leaf: _$E2` + `#include` of the initializer's file);
  - the thin row is compiled (cc.py, OBJDIR) and the data symbol its `_$E2` relocates to is read from the object (its own ?A0x hash);
  - reloc_bindings.tsv: every data-symbol line the thunk row witnessed (the stand-in spelling, or an older anonymous variant) is deleted
    and the thin row's measured datum spelling is added at the datum, witnessed by the thunk row;
  - descriptive_names.tsv: the datum's line, if any, is retired (R10 (4));
  - einit_anchors.tsv: the `P` line appended.
Prints one line per pair."""
import csv, os, re, subprocess, sys
LINES, P3, OBJ = sys.argv[1:4]; os.makedirs(OBJ, exist_ok=True)
sys.path.insert(0, 'tools/decomp_pipeline'); sys.path.insert(0, 'tools/decomp_pipeline/linux_lane/lane_tools/pk_all'); sys.dont_write_bytecode = True
import naming_status as NS, pk_all as PK
ent = NS.landed_rows()
idn = {r['init']: r for r in csv.DictReader(open(P3), delimiter='\t')}
lines = [l.split('\t') for l in open(LINES, encoding='utf-8').read().splitlines()[1:] if l.strip()]
tp = 'rebuild/oracles/reloc_bindings.tsv'; tab = open(tp, encoding='utf-8', errors='replace').read().rstrip('\n').split('\n')
dp = 'rebuild/oracles/descriptive_names.tsv'; de = open(dp, encoding='utf-8').read().rstrip('\n').split('\n')
for x in lines:
    a = x[0]; r = idn[a]; th, d = r['thunk'], r['datum']
    src = 'rebuild/src/compiled/' + ent[th]['Source']
    open(src, 'w', encoding='utf-8').write('// Leaf: _$E2\n// P4B_TOOLS_PROC fixture: Option S thin row of the initializer 0x%s\n#include "../src/compiled/%s"\n'
                                          % (a.upper(), ent[a]['Source']))
    o = os.path.join(OBJ, th + '.obj')
    rc = subprocess.run([sys.executable, '-I', 'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py', src, o], capture_output=True, text=True)
    syms, secs, raw, relocs = PK.coff(o); fns = PK.functions(syms, secs)
    sec, a0, a1, cls = fns['_$E2']
    ds = sorted({n for off, n, ty in relocs(sec) if a0 <= off < a1 and NS._DATA_SYM.match(n)})
    assert len(ds) == 1 and NS.anon_strip(ds[0]) == x[5], (th, ds)
    old = [l for l in tab[1:] if l.split('\t')[2:3] == [th] and NS._DATA_SYM.match(l.split('\t')[0])]
    tab = [l for l in tab if l not in old] + ['%s\t%s\t%s' % (ds[0], d, th)]
    nd = [l for l in de[1:] if l.split('\t')[0].strip().lower().replace('0x', '').zfill(8) == d]
    de = [l for l in de if l not in nd]
    print('PAIR', a, th, d, 'thin datum', ds[0], 'deleted', ' '.join(l.split('\t')[0] for l in old), 'descriptive retired', len(nd))
open(tp, 'w', encoding='utf-8').write('\n'.join(tab) + '\n')
open(dp, 'w', encoding='utf-8').write('\n'.join(de) + '\n')
with open('rebuild/oracles/einit_anchors.tsv', 'a', encoding='utf-8') as f:
    for x in lines: f.write('\t'.join(x) + '\n')
