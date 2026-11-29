#!/usr/bin/env python3
"""reserved486.py: stay-off set -> work/reserved486.txt (bare lowercase addrs): every pending/*/RESERVED.tsv address, the standing held rows
(BRIEF_NF_BATCH hard rules), and every address T3_PORT_QUEUE.tsv mentions."""
import glob, re, os
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); R = '/home/user/FableDecomp'
H = '0x00B4D370 0x00BD3070 0x00890250 0x0091C080 0x0052C7E0 0x00A254A0 0x00ADC190 0x00ADC250 0x00ADC4E0 0x00ADCB90 0x00ADCE60 0x00BE8E60 0x00BFBD80 0x00BE6090 0x00BFB590 0x00962A90 0x006BE080'.split()
s = {h[2:].lower() for h in H}
for f in glob.glob(R + '/rebuild/candidates/manual/pending/*/RESERVED.tsv'):
    for l in open(f, encoding='utf-8', errors='replace'):
        for m in re.findall(r'\b(?:0x)?(00[0-9a-fA-F]{6})\b', l): s.add(m.lower())
t3 = set(m.lower() for m in re.findall(r'\b(?:0x)?(00[0-9a-fA-F]{6})\b', open(R + '/rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv', encoding='utf-8', errors='replace').read()))
open(A + '/work/reserved486.txt', 'w').write('\n'.join(sorted(s)) + '\n')
open(A + '/work/t3mention486.txt', 'w').write('\n'.join(sorted(t3)) + '\n')
print('reserved', len(s), 't3', len(t3))
