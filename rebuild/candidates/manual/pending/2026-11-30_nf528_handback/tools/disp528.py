#!/usr/bin/env python3
"""disp528.py: work/DISPOSITION.tsv (addr, state, reason) for every item 3 pair not in a batch, from the two screens + abs rescreen, META
harness and I3_SELECT exclusions; B2 rows read `batch` (gated / held decided later by hand)."""
M = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF528'
import re
sel = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in list(open(M + '/work/I3_SELECT.tsv'))[1:]}
meta = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(M + '/work/i3gen/META.tsv')}
def scr(f):
    d = {}
    try:
        for l in open(f'{M}/work/{f}/SCREEN.tsv'):
            q = l.rstrip('\n').split('\t')
            if len(q) > 3: d[q[0]] = q
    except OSError: pass
    return d
s1, s2 = scr('scr3'), scr('scr3abs')
b2 = set(open(M + '/batches/B2/rows.txt').read().split())
hold = {'004317b0': 'pk: leaf-referenced NEQ pick-any ??1CUIMiscThingsDef@NUISystem@@UAE@XZ (0x004317D0, leaf y reach y) + reach-y NEQ _Rb_tree copies (R502-2)',
        '00903249': 'pk: gained reach-y NEQ ??1?$vector@V?$CIntelligentPointer@VCThing@@@@... (0x004406D0) and reach-y NOADDR STL copies (R524-1)'}
o = open(M + '/work/DISPOSITION.tsv', 'w')
for a, q in sel.items():
    if q[8] != '-': continue
    if a in b2: o.write(f'{a}\tbatch\tB2\n'); continue
    h = meta.get(a, ['', '', '', '', '', '', '', '?'])[7]; tc = q[4].startswith('CTC') or 'CTCBASE' in q[3]
    r1 = s1.get(a); r2 = s2.get(a)
    if a in hold: st, why = 'screened_out', 'pk_hold'
    elif r1 is None: st, why = 'screened_out', 'not probed'
    elif r1[1] == '?' and (r2 is None or r2[1] == '?'): st, why = 'screened_out', 'compile_timeout (VC7.1 > 60 s; rescreen > 600 s or not reached)'
    elif r1[1] == '0' and r1[2] == 'n': st, why = 'screened_out', 'no_vftable_emission (out-of-line user ctor; `p->T::~T()` harness emits no ??_7 / ??_G): waits for P7'
    elif r1[1] == '0' and r1[2] == 'y' and r1[3] != 'source_a=yes': st, why = 'screened_out', 'leaf_differs (header class body differs from retail: ??_G length)'
    elif r1[1] in ('1', '2'):
        e = r1[8]; r2e = r2[8] if r2 and r2[1] in ('1', '2') else ''
        if 'C2259' in e:
            if r2 is None: why = 'abstract_no_optin (no own-header opt-in declares the overrides)' + ('; TC class: also needs its ctor (P7)' if tc else '')
            elif r2[1] == '0': why = 'abstract_fixed_but_leaf_fail'
            elif r2[1] == '?': why = 'abstract_optin_compile_timeout (rescreen > 600 s)'
            else: why = 'abstract_optin_insufficient (' + re.sub(r"'[^']*'", 'X', r2e)[:60] + ')'
        elif 'C2512' in e or 'C2514' in e: why = 'no_default_ctor (out-of-line user ctor): waits for P7'
        else: why = 'header_config_compile_error (' + re.sub(r"'[^']*'", 'X', e)[:70] + ')'
        st = 'screened_out'
    else: st, why = 'screened_out', 'other'
    o.write(f'{a}\t{st}\t{why}\n')
