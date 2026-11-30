#!/usr/bin/env python3
"""recheck527.py: R499-8 re-check of NF525's candidate pairs against the working tree: the row's source still carries its old self
(the screen's pair_self, as the // Leaf: line or in the text), no T3_PORT_QUEUE line names 0x<ADDR> in any column, not in HEADER_QUEUE,
not NF525's landing rows, not NF526's rows / locks, and the nflocks owner. Writes work/recheck.tsv."""
import os, re, sys, glob
R = '/home/user/FableDecomp'; W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); S = os.environ['S']
t3 = open(f'{R}/rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv', encoding='utf-8').read().lower()
hq = open(f'{R}/rebuild/candidates/manual/naming/HEADER_QUEUE.tsv', encoding='utf-8').read().lower()
nf525 = set('00647ab4 0055bae0 0055bbf0 0055bde0 0043cb60 008db030 00991c10 00405a10 004cbe00 00403f90 006c5080'.split())
stay = {'0052eec0', '00548790'}
nf526 = set()
for l in open(f'{S}/r29/HEADER_LANE_SCREEN_hp30.tsv', encoding='utf-8'):
    q = l.rstrip('\n').split('\t')
    if len(q) > 3 and q[3] in ('yes', 'opt-in'): nf526.add(q[1].lower())
nf526 |= {'004431c0', '00443bd0', '00443c10', '00454f7c'}
try: nf526 |= set(x.lower() for x in re.findall(r'\b(00[0-9A-Fa-f]{6})\b', open(f'{S}/w22/agentNF526/LOCKS.txt').read()))
except Exception: pass
out = open(f'{W}/work/recheck.tsv', 'w')
out.write('target\theader\tstatus\tnotes\n')
for l in open(f'{W}/work/cands.tsv', encoding='utf-8'):
    q = l.rstrip('\n').split('\t'); a = q[0]; hdr = q[4]; pself = q[2]; src = q[13]
    notes = []
    p = f'{R}/rebuild/src/compiled/{src}'
    if not os.path.exists(p): notes.append('NO_SOURCE')
    else:
        txt = open(p, encoding='utf-8', errors='replace').read()
        m = re.search(r'^//\s*Leaf:\s*(\S+)', txt, re.M)
        if q[1] in txt and (m and m.group(1) == q[1]): notes.append('ALREADY_SLOT')
    if ('0x' + a) in t3: notes.append('T3')
    if a in hq or ('0x' + a) in hq: notes.append('HEADER_QUEUE')
    if a in nf525: notes.append('NF525')
    if a in stay: notes.append('STAYOFF')
    if a in nf526: notes.append('NF526?')
    o = f'{S}/w22/nflocks/{a}/owner'
    own = open(o).read().strip() if os.path.exists(o) else 'released'
    if own not in ('released', 'NF527'): notes.append('LOCK:' + own)
    out.write(f"{a}\t{hdr}\t{'OK' if not notes else 'CHECK'}\t{','.join(notes)}\n")
