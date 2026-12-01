#!/usr/bin/env python3
"""vtdef568.py <batch> [<plant_addr> <plant_obj>]: per row, the ??_7 / ??_G / ??_E / ??_R symbols each object DEFINES (llvm-nm),
HEAD (work/wd_<b>h) v new (work/wd_<b>n): gained / lost. With a plant, <plant_obj> stands in as <plant_addr>'s new object."""
import sys, os, re, subprocess, glob
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); b = sys.argv[1]; B = W + '/batches/' + b
plant = {sys.argv[2]: sys.argv[3]} if len(sys.argv) > 3 else {}
def defs(o):
    r = subprocess.run(['llvm-nm', '--defined-only', o], capture_output=True, text=True).stdout
    return set(l.split()[-1] for l in r.splitlines() if re.search(r' \?\?_[7GER]', l))
def obj(side, a): return glob.glob(W + '/work/wd_%s%s/*/*/%s/%s.obj' % (b, side, a, a))[0]
out = ['address\thead_n\tnew_n\tgained\tlost']; tot = 0
for a in open(B + '/rows.txt').read().split():
    h = defs(obj('h', a)); n = defs(plant.get(a) or obj('n', a)); g, l = n - h, h - n; tot += len(g) + len(l)
    out.append('%s\t%d\t%d\t%s\t%s' % (a, len(h), len(n), ' '.join(sorted(g)), ' '.join(sorted(l))))
out.append('TOTAL_CHANGES\t%d' % tot)
print('\n'.join(out))
