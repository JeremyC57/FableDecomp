#!/usr/bin/env python3
"""s1res487.py <gen out dir>: generator residue restricted to the step-1 lines (NF489 abicut485 BOTH / P_FITS / P_FITS_REG lines and the
R481-7 base-destructor lines), with the abicut verdict."""
import csv, sys
S = '/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad'
ab = {(l[0], l[2]): l for l in list(csv.reader(open(S + '/w22/agentNF568/evidence/abicut485.tsv'), delimiter='\t'))[1:]}
for l in list(csv.reader(open(sys.argv[1] + '/RESIDUE.tsv'), delimiter='\t'))[1:]:
    t, s, a, why = l[:4]
    if (a, s) in ab or 'destructor identity' in why:
        v = ab.get((a, s), [''] * 12)
        print('\t'.join([a, t, s[:60], v[11], why[:150]]))
