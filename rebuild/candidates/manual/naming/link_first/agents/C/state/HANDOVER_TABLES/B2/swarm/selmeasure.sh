#!/bin/bash
# selmeasure.sh : for every prepared kit the official home_change.py --report on the trial objects (HEAD h, kit n); which strong -> pick-any changes still need account A's MAY list. Read-only on the kits
S=SCRATCH; T=$S/wt_census; HC=$T/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/home_change.py; O=$S/swarm/sel; mkdir -p $O
one() { K=$1; I=$2; H=$3; N=$4; python3 - $K $I $H $N $O/$K.measure.tsv <<'P'
import sys,os,re
K,I,H,N,out=sys.argv[1:]; T='SCRATCH/wt_census/rebuild/'
import glob
self_={}
for l in open(T+'oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t'); self_.setdefault(q[0],q[1] if len(q)>1 else '')
def leaf(p):
    m=re.search(r'^// Leaf:\s*(\S+)',open(p,encoding='latin-1').read(),re.M) if p and os.path.exists(p) else None
    return m[1] if m else None
ob=lambda d,r:next((p for p in (d+'/%s.obj'%r,d+'/%s.new.obj'%r,d+'/%s.head.obj'%r) if os.path.exists(p)),d+'/%s.obj'%r)
w=open(out,'w')
for r in open(I+'/rows.txt').read().split():
    if not re.fullmatch('[0-9a-f]{8}',r): continue
    h=next(iter(glob.glob(T+'src/compiled/%s/%s/*_%s.cpp'%(r[:2],r[2:4],r))),None); lh=leaf(h) or self_.get(r,'?'); ln=leaf(I+'/src/%s.cpp'%r) or lh
    w.write('\t'.join((r,os.path.abspath(ob(H,r)),os.path.abspath(ob(N,r)),lh,ln))+'\n')
P
python3 $HC --report $I $O/$K.measure.tsv > $O/$K.report.txt 2>&1; echo "$K rc $? | $(grep summary $O/$K.report.txt) | file faults: $(python3 -c "
import sys;sys.argv=['x'];sys.path.insert(0,'$(dirname $HC)');import home_change as h;print(len(h.read('$I')[1]))")"; }
L=$S/lanes; cd $S
for k in C_NHEAD_3 C_NMIX_11 C_NMIX_17 C_NTEXT_7; do one $k $L/CB3/in/$k $L/CB3/nv/vtp/$k/h $L/CB3/nv/vtp/$k/n & done; for p in C_NTEXT_8:t8 C_WSCRIPT_1:ws1 C_NSOUND_2:n2; do k=${p%:*}; one $k $L/CD2/in/$k $L/CD2/${p#*:}/obj/h $L/CD2/${p#*:}/obj/n & done; wait
