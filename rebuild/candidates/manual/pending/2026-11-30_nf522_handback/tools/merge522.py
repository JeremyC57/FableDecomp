#!/usr/bin/env python3
"""merge522.py <T1_full.tsv> <cen_a.tsv> <scr.tsv> <out T1_STATUS.tsv>: NF521's T1_STATUS columns (binder_spelling restored past the
160-char cut) + census522 / flags522 / screen columns. screen522: held_nf523 | held_hp27 | already_pdb | held_t3 | stale | needs_port | hdr_unincluded | tryable_shape | other."""
import sys
st, cen, scr, out = sys.argv[1:5]
C = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in list(open(cen))[1:]}
h = open(scr).readline().rstrip('\n').split('\t')
R = {l.split('\t')[0]: dict(zip(h, l.rstrip('\n').split('\t'))) for l in list(open(scr))[1:]}
fo = open(out, 'w')
NF523 = {'0043fd40','0043fd80','004407b0','00444d90','00444dd0','00444e10','00444e50','00445270','004452e0'}
HP27 = {'0043b570','00442d50','00442e60','00443840','00443930','004446e0','004448a0','0064d3da','006542a4','0043fcf0'}
SH = ('qual_only', 'neutral', 'name_only', 'risky')
for i, l in enumerate(open(st)):
    q = l.rstrip('\n').split('\t')
    if i == 0:
        fo.write('\t'.join(q[:11] + ['census522', 'flags522', 'thdr522', 'inc522', 'member522', 'local522', 't3b522', 'stale522', 'screen522']) + '\n'); continue
    o = q[0]; c = C[o]; r = R[o]
    ab = {q[1].lower(), q[3].lower()}
    if ab & NF523 or any(0x00443190 <= int(x, 16) <= 0x00443CA0 for x in ab): s = 'held_nf523'
    elif ab & HP27: s = 'held_hp27'
    elif c[2] == 'identical': s = 'already_pdb'
    elif r['t3b'] != '-': s = 'held_t3'
    elif r['stale'] != '-': s = 'stale'
    elif r['thdr'] != '-' and r['inc'] == 'no' and r['local'] != '-': s = 'needs_port'
    elif r['thdr'] != '-' and r['inc'] == 'no': s = 'hdr_unincluded'
    elif c[2].startswith(SH) and (q[2].startswith(('??$', '??_G')) or q[4].startswith('??$')): s = 'shape_template_or_G'
    elif c[2].startswith(SH): s = 'tryable_shape'
    else: s = 'other'
    fo.write('\t'.join(q[:11] + [c[2], c[3] or '-', r['thdr'], r['inc'], r['member'], r['local'], r['t3b'], r['stale'], s]) + '\n')
