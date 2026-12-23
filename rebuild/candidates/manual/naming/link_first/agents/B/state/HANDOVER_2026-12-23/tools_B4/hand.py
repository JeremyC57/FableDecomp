#!/usr/bin/env python3
"""hand.py KDIR OWNER... : HAND.tsv lines from the leaf relocations of out/_work/obj/OWNER.{head,new}.obj (leaf = // Leaf of KIT new
spelling); pairs differing relocation symbols in order of first use; target from bind.tsv (new spelling, else old)."""
import sys, os, subprocess, re
S = os.environ['S']; K = sys.argv[1]
bind = {}
for l in open(S + '/p9_b4/bind.tsv'):
    f = l.rstrip('\n').split('\t')
    if len(f) >= 2: bind.setdefault(f[0], f[1])
leafeq = {}
for l in open(K + '/out/LEAFEQ.tsv'):
    pass
def relocs(obj, leafsub):
    out = subprocess.run(['llvm-objdump', '-dr', '--no-show-raw-insn', obj], capture_output=True, text=True).stdout
    secs = re.split(r'\n(?=[0-9a-f]+ <)', out); best = []
    for s in secs:
        m = re.match(r'[0-9a-f]+ <(.*?)>:', s)
        if not m or not m.group(1).startswith(leafsub): continue
        r = []
        for x in re.findall(r'IMAGE_REL_I386_\w+\s+(\S+)', s):
            if x not in r: r.append(x)
        if len(s) > len(''.join(best)): best = r
    return best
for o in sys.argv[2:]:
    kit = [l.split('\t') for l in open(K + '/KIT.tsv')][1:]
    sp = [k[5] for k in kit if k[6] == o][0]
    m = re.match(r'(\?\?\$\w+@|\?\w+@)', sp); sub = m.group(1)
    h = relocs(f'{K}/out/_work/obj/{o}.head.obj', sub); n = relocs(f'{K}/out/_work/obj/{o}.new.obj', sub)
    hh = [x for x in h if x not in n]; nn = [x for x in n if x not in h]
    for a, b in zip(hh, nn): print(f'{o}\t{a}\t{b}\t{bind.get(b) or bind.get(a) or "?"}')
    if len(hh) != len(nn): print(f'# {o} unpaired head {hh[len(nn):]} new {nn[len(hh):]}', file=sys.stderr)
