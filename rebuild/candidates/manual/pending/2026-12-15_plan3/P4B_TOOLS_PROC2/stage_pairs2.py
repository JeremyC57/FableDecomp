#!/usr/bin/env python3
"""stage_pairs2.py EINIT_ANCHORS.tsv P3_IDENTITY.tsv KITDIR RUNDIR : the measurement fixture for P4B_TOOLS_PROC2's third dump diff (it
replaces P4B_TOOLS_PROC's stage_pairs.py, whose thunk-spelling table adds apply_table rejects as `dup`). Run from a clean worktree root; it
edits that tree in place (the caller resets it). It stages only what a pair kit can stage and leaves every oracle line to gate step 4p:
  - each stand-in thunk row becomes an Option S thin row of its initializer (`// Leaf: _$E2` + one `#include` of the initializer's file);
  - reloc_bindings.tsv: each stand-in spelling the thunk witnessed (`?g_AutoTinyThunkObject_<datum>@@3UAutoTinyThunkTarget@@A`) is deleted
    (the TABLE_CHANGES delete a pair kit carries); NO spelling is added (the thin row's own ?A0x spelling of the static is `dup` modulo the
    hash beside the initializer's). An anonymous-namespace variant the thunk already witnesses (SClockTurnAnim) is kept, as P4B_EP7 keeps it;
  - descriptive_names.tsv: the datum's line, if any, is retired (R10 (4); a kit's DESCRIPTIVE.tsv delete);
  - every initializer and thin thunk is compiled (cc.py) to RUNDIR/lv/<aa>/<bb>/<addr>/<addr>.obj, as step 4 leaves them;
  - KITDIR gets FILES.tsv (the staged thunk sources), OPTION_S.tsv, OWNERS.tsv, an empty ROWS.txt, EINIT_ANCHORS.tsv (the P lines given);
    RUNDIR gets rows.txt (thunks and initializers). EINIT_THUNKS.tsv is written by the caller from step 4p's measured thunk column.
Prints one line per pair."""
import csv, os, re, subprocess, sys, shutil
LINES, P3, KD, RD = sys.argv[1:5]
sys.path.insert(0, 'tools/decomp_pipeline'); sys.dont_write_bytecode = True
import naming_status as NS
ent = NS.landed_rows()
idn = {r['init']: r for r in csv.DictReader(open(P3), delimiter='\t')}
lines = [l.split('\t') for l in open(LINES, encoding='utf-8').read().splitlines()[1:] if l.strip()]
tp = 'rebuild/oracles/reloc_bindings.tsv'; tab = open(tp, encoding='utf-8', errors='replace').read().rstrip('\n').split('\n')
dp = 'rebuild/oracles/descriptive_names.tsv'; de = open(dp, encoding='utf-8').read().rstrip('\n').split('\n')
os.makedirs(KD, exist_ok=True); os.makedirs(RD, exist_ok=True)
def cc(a):
    o = os.path.join(RD, 'lv', a[:2], a[2:4], a); os.makedirs(o, exist_ok=True)
    r = subprocess.run([sys.executable, '-I', 'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py', 'rebuild/src/compiled/' + ent[a]['Source'],
                        os.path.join(o, a + '.obj')], capture_output=True, text=True)
    assert os.path.exists(os.path.join(o, a + '.obj')), (a, r.stdout[-400:], r.stderr[-400:])
files, opt, own = [], [], []
for x in lines:
    a = x[0]; r = idn[a]; th, d = r['thunk'], r['datum']
    src = 'rebuild/src/compiled/' + ent[th]['Source']
    open(src, 'w', encoding='utf-8').write('// Leaf: _$E2\n// P4B_TOOLS_PROC2 fixture: Option S thin row of the initializer 0x%s\n#include "../src/compiled/%s"\n'
                                          % (a.upper(), ent[a]['Source']))
    old = [l for l in tab[1:] if l.split('\t')[2:3] == [th] and l.split('\t')[0].startswith('?g_AutoTinyThunkObject_')]
    tab = [l for l in tab if l not in old]
    nd = [l for l in de[1:] if l.split('\t')[0].strip().lower().replace('0x', '').zfill(8) == d]
    de = [l for l in de if l not in nd]
    cc(a); cc(th)
    files.append(src); opt.append((th, a)); own += [(th, '_$E2'), (a, '_$E1')]
    print('PAIR', a, th, d, 'stand-in deleted', ' '.join(l.split('\t')[0] for l in old) or '-', 'descriptive retired', len(nd))
open(tp, 'w', encoding='utf-8').write('\n'.join(tab) + '\n')
open(dp, 'w', encoding='utf-8').write('\n'.join(de) + '\n')
with open(os.path.join(KD, 'FILES.tsv'), 'w') as f:
    f.write('staged_path\tsha1\tlines\tscratch_location\tkind\thead_sha1\n' + ''.join('%s\t-\t-\t-\treplace\t-\n' % s for s in files))
with open(os.path.join(KD, 'OPTION_S.tsv'), 'w') as f: f.write('thin\tparent\n' + ''.join('%s\t%s\n' % p for p in opt))
with open(os.path.join(KD, 'OWNERS.tsv'), 'w') as f: f.write('address\tleaf\n' + ''.join('%s\t%s\n' % p for p in own))
open(os.path.join(KD, 'ROWS.txt'), 'w').close()
shutil.copy(LINES, os.path.join(KD, 'EINIT_ANCHORS.tsv'))
with open(os.path.join(RD, 'rows.txt'), 'w') as f: f.write(''.join(p[0] + '\n' for p in own))
