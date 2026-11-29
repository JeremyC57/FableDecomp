#!/usr/bin/env python3
"""thin505.py <b> (NF505 item 3, F504-5 / R502-7): each anchored initializer's atexit thunk (rebuild/oracles/einit_anchors.tsv) becomes an
Option S THIN row of its owner: `// Leaf: _$E2` plus `#include "../src/compiled/<owner>"`, no code of its own (the compiler emits the
`_$E2` destructor thunk from the owner's one definition of the datum). The thunk address is read from the owner's retail `push offset`
operand that its compiled `_$E1` relocates to `_$E2` (checked after the compile by einitev505.py; here only the candidate is taken from
the retail push before `call _atexit`, and it must be a landed stand-in thunk row). The label is the PDB proc string
`dynamic atexit destructor for '<X>'' (Ego_r and FableWin object function lists, same object as the anchor). The thin row keeps its
landed standalone test (NF284 D2). Writes batches/<b>/{rows,orig/rows,orig/tests,evidence,head}, rows.txt, THIN.tsv, CATALOG.tsv lines,
UNITS.tsv_in (owner unit), route.txt. No compile."""
import os, re, sys, csv, shutil, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
W = str(nf.A); b = sys.argv[1]; B = W + '/batches/' + b; R = '/home/user/FableDecomp'
for d in ('rows', 'orig/rows', 'orig/tests', 'tests', 'evidence', 'head'): os.makedirs(B + '/' + d, exist_ok=True)
cat = nf.catalog()
anc = [r for r in csv.DictReader(open(R + '/rebuild/oracles/einit_anchors.tsv', encoding='utf-8'), delimiter='\t')]
pf = {}
for fn in ('egor_obj_functions.tsv', 'fablewin_obj_functions.tsv'):
    for l in open(R + '/ghidra_out/' + fn, encoding='utf-8', errors='replace'):
        f = l.rstrip('\n').split('\t')
        if len(f) > 5 and 'dynamic atexit destructor for' in f[5]: pf.setdefault((fn, f[0].lower()), []).append(f[5])
rows, thin, catl, units, hold = [], [], [], [], []
for r in anc:
    own = r['row'].lower(); X = r['X']
    rb = bytes.fromhex(cat[own]['bytes'])
    cands = [struct.unpack_from('<I', rb, i + 1)[0] for i in range(len(rb) - 10) if rb[i] == 0x68 and rb[i + 5] == 0xE8]
    th = ['%08x' % c for c in cands if ('%08x' % c) in cat and 'GlobalMethodTailThunk' in (nf.field('%08x' % c, 'Source') or '')]
    if len(th) != 1: hold.append((own, 'thunk candidates %s' % th)); continue
    t = th[0]
    lab = []
    for fn, ob in (('egor_obj_functions.tsv', r['egor_object']), ('fablewin_obj_functions.tsv', r['fablewin_object'])):
        lab.append([p for p in pf.get((fn, ob.lower()), []) if p.endswith("for '%s''" % X)])
    if not (len(lab[0]) == 1 and lab[0] == lab[1]): hold.append((own, 'label not one and equal in both PDB object lists: %s' % lab)); continue
    label = lab[0][0]
    osrc = nf.field(own, 'Source'); tsrc = nf.field(t, 'Source'); tt = nf.field(t, 'TestSource')
    shutil.copy(R + '/rebuild/src/compiled/' + tsrc, B + '/orig/rows/%s.cpp' % t)
    if tt and os.path.exists(R + '/rebuild/tests/' + tt): shutil.copy(R + '/rebuild/tests/' + tt, B + '/orig/tests/%s_test.cpp' % t)
    old_leaf = (re.search(r'^// Leaf:\s*(\S+)', open(R + '/rebuild/src/compiled/' + tsrc, encoding='utf-8').read(), re.M) or [None, ''])[1]
    txt = ('// %s -- run the owner TU\'s datum destructor at exit (`mov ecx,offset %s ; jmp` the class destructor)\n'
           '// Leaf: _$E2\n'
           '// Retail: Fable.exe (TLC, VC7.1) @ 0x%s; registered with atexit by the dynamic initializer 0x%s (its compiled `_$E1` relocates\n'
           '//   `push offset _$E2` to this address: NF505 einitev505, the retail push operand).\n'
           '// Identity (NF505 item 3, R502-7 / F504-5): Ego_r.pdb %s and FableWin.pdb %s list this proc string; the owner is anchored\n'
           '//   (rebuild/oracles/einit_anchors.tsv, X = %s). Was the stand-in %s.\n'
           '// TU (Option S, owner 0x%s): the compiler emits this function as _$E2 from the datum\'s definition in its initializer\'s\n'
           '//   translation unit, included below with no code of its own.\n'
           '#include "../src/compiled/%s"\n') % (label, X, t.upper(), own.upper(), r['egor_object'], r['fablewin_object'], X, old_leaf, own.upper(), osrc)
    open(B + '/rows/%s.cpp' % t, 'w', encoding='utf-8').write(txt)
    rows.append(t); thin.append((own, t, X, label, old_leaf)); units.append((t, own)); catl.append((t, label))
open(B + '/rows.txt', 'w').write(''.join(a + '\n' for a in rows))
open(B + '/THIN.tsv', 'w').write('owner\tthunk\tX\tlabel\told_leaf\n' + ''.join('\t'.join(x) + '\n' for x in thin))
open(B + '/CATALOG_LINES.tsv', 'w').write('address\tlabel\n' + ''.join('\t'.join(x) + '\n' for x in catl))
open(B + '/UNITS.tsv_in', 'w').write(''.join('\t'.join(x) + '\n' for x in units))
open(B + '/HOLDS_GEN.tsv', 'w').write(''.join('\t'.join(x) + '\n' for x in hold))
open(B + '/route.txt', 'w').write('NF505 item 3 (F504-5, R502-7): each anchored initializer\'s stand-in atexit thunk becomes an Option S thin row (`// Leaf: _$E2`) of its owner')
print('thin505', b, 'rows', len(rows), 'holds', hold)
