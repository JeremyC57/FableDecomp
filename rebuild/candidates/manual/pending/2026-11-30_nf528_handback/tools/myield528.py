#!/usr/bin/env python3
"""myield528.py: MACRO_YIELD.tsv from work/I3_SELECT.tsv (macro set per pair), work/i3gen/META.tsv (harness), work/scr3/SCREEN.tsv (first
screen), work/scr3abs/SCREEN.tsv (abstract-fix rescreen, if any) and work/DISPOSITION.tsv (addr <TAB> gated|held|screened_out <TAB> reason).
Columns: macro, pairs, probed, gated, held, reasons for each miss (counted)."""
import collections, os
M = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF528'
sel = [l.rstrip('\n').split('\t') for l in open(M + '/work/I3_SELECT.tsv')][1:]
disp = {}
if os.path.exists(M + '/work/DISPOSITION.tsv'):
    for l in open(M + '/work/DISPOSITION.tsv'):
        q = l.rstrip('\n').split('\t'); disp[q[0]] = q[1:]
scr = {}
for f in ('scr3', 'scr3abs'):
    p = f'{M}/work/{f}/SCREEN.tsv'
    if os.path.exists(p):
        for l in open(p):
            q = l.rstrip('\n').split('\t')
            if len(q) > 3: scr[q[0]] = q
g = collections.OrderedDict()
for q in sel:
    k = q[3] if len(q[3]) < 120 else q[3][:60] + '...(' + str(q[3].count('+') + 1) + ' macros)'
    d = g.setdefault(k, dict(pairs=0, probed=0, gated=0, held=0, miss=collections.Counter()))
    d['pairs'] += 1; a = q[0]
    if q[8] != '-': d['miss']['excluded:' + q[8].split(':')[0]] += 1; continue
    if a in scr: d['probed'] += 1
    st = disp.get(a, ['screened_out', 'not probed'])
    if st[0] == 'gated': d['gated'] += 1
    elif st[0] == 'held': d['held'] += 1; d['miss']['held:' + st[1]] += 1
    else: d['miss'][st[1]] += 1
o = open(M + '/MACRO_YIELD.tsv', 'w'); o.write('macro\tpairs\tprobed\tgated\theld\tmiss_reasons\n')
for k, d in sorted(g.items(), key=lambda x: -x[1]['pairs']):
    o.write('\t'.join([k, str(d['pairs']), str(d['probed']), str(d['gated']), str(d['held']), '; '.join(f'{r} {n}' for r, n in d['miss'].most_common())]) + '\n')
print('written', len(g))
