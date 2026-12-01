#!/usr/bin/env python3
"""t3scan2b.py <batch> [extra addr...]: T3_PORT_QUEUE.tsv lines whose columns 2 / 3 name `0x<addr>` (any case) for a row of the batch's
rows.txt, any relocation target of a row's HEAD or new leaf (evidence/callee/*_{head,new}.tsv from g569), or an extra address.
Prints: line number, tag (col 1), matched address, row|target|extra, column 2 VERBATIM, column 3 (first 200 chars)."""
import sys, re, glob
W = '/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/wfn2/P2'; b = sys.argv[1]; B = f'{W}/batches/{b}'
rows = [l.strip().lower() for l in open(f'{B}/rows.txt') if l.strip()]
tg = {a: 'row' for a in rows}
for f in glob.glob(f"{B}/evidence/callee/*_head.tsv") + glob.glob(f"{B}/evidence/callee/*_new.tsv"):
    for l in open(f):
        q = l.split('\t')
        if re.match(r'^[0-9a-f]{8}$', q[0]): tg.setdefault(q[0], 'target')
for a in sys.argv[2:]: tg.setdefault(a.lower().replace('0x', ''), 'extra')
for i, l in enumerate(open('/home/user/FableDecomp/rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv', encoding='utf-8').read().splitlines(), 1):
    q = l.split('\t')
    if len(q) < 3: continue
    hits = {m.lower() for m in re.findall(r'0x([0-9a-fA-F]{8})', q[1] + ' ' + q[2])} & set(tg)
    for h in sorted(hits): print(f'{i}\t{q[0]}\t{h}\t{tg[h]}\t{q[1]}\t{q[2][:200]}')
