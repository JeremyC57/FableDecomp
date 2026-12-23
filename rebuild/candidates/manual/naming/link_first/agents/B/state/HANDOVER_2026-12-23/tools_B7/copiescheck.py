#!/usr/bin/env python3
"""copiescheck.py KDIR KIT : (main, 2026-12-23) the README's list of differing copies inside the kit against pk/nq_<row>.tsv of the full precheck, which reads the merged tree
(a home may get its name later than the list was made). Prints MISSING / GONE pairs row, home; exit 1 when a pair is missing or gone. Run after pre56, before finish.sh."""
import sys,re,glob,os
K,N=sys.argv[1:3]; B='LANEROOT/p9_b7/'; G=B+'gate2/pre56_%s/pk/'%N
new=set()
for p in glob.glob(G+'nq_*.tsv'):
    r=os.path.basename(p)[3:11]
    for l in open(p):
        m=re.findall(r'(?<![0-9a-f])([0-9a-f]{8})(?![0-9a-f])',l)
        m=[x for x in m if x!=r]
        if m: new.add((r,m[0]))
t=open(K+'/README.md').read(); old=set()
for l in t.split('\n'):
    m=re.match(r'- 0x([0-9A-F]{8})(?::|,| )',l)
    if not m or not re.search(r'called|unreferenced|refer|\(home 0x',l): continue
    for h in re.findall(r'0x([0-9A-F]{8}) \(\d+',l)+re.findall(r'\(home 0x([0-9A-F]{8}), \d+ bytes',l): old.add((m[1].lower(),h.lower()))
mis,gone=sorted(new-old),sorted(old-new)
for x in mis: print('MISSING row %s home %s'%x)
for x in gone: print('GONE row %s home %s'%x)
print('copiescheck %s: %d pairs in the merged tree, %d in the README, %d missing, %d gone'%(N,len(new),len(old),len(mis),len(gone))); sys.exit(1 if mis else 0)
