#!/bin/bash
# xhandall.sh KIT FOLDER: HAND lines for names that only the unwind code of a row calls (xhand.py write), and the same lines for the unwind rows (01...) of that row
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; k=$1; f=$2; cd $W
PYTHONPATH=$L/v12/one03/t python3 $L/v12/one03/t/xhand.py $L/v12/$f/obj_old $L/v12/$f/obj $L/k/$k/HAND.tsv $L/v12/$f/all.lst write | grep -v "^$" > $L/pm/xhand_$k.out
python3 - $L/k/$k <<'P'
import os,sys,re,glob
K=sys.argv[1]; H=glob.glob(os.environ['L']+'/v12/one03/kt/head_*')[0]+'/rebuild/src/compiled/'
Q=[l.rstrip('\n').split('\t') for l in open(K+'/HAND.tsv')]; have={(q[0],q[1]) for q in Q}
par={}
U=[l.split('\t')[0].strip() for l in open(K+'/model.tsv')] if os.path.exists(K+'/model.tsv') else []
U=[u for u in U if re.match(r'01[0-9a-f]{6}$',u)]
for u in U:
    t=open(glob.glob(H+'%s/%s/*_%s.cpp'%(u[:2],u[2:4],u))[0],encoding='latin-1').read(); m=re.findall(r'#include "\.\./src/compiled/[^"]*_([0-9a-f]{8})\.cpp"',t)
    if m: par[u]=m[-1]
X=[l.split() for l in open(os.environ['L']+'/pm/xhand_%s.out'%os.path.basename(K)) if len(l.split())==3 and re.match('[0-9a-f]{8} ',l)]
n=0
with open(K+'/HAND.tsv','a') as f:
    for u,p in par.items():
        for a,o,w in X:
            if a==p and (u,o) not in have: have.add((u,o)); f.write('%s\t%s\t%s\t-\n'%(u,o,w)); n+=1
print(os.path.basename(K),'parents',len({x[0] for x in X}),'lines',len(X),'unwind lines',n)
P
