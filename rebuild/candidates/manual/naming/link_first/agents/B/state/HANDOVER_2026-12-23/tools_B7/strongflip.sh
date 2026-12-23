#!/bin/bash
# strongflip.sh K.. : rows whose HAND self keeps its name but whose object turns it from strong to pick-any (refdiff.py / newself.py do not see them)
B=LANEROOT/p9_b7
for k in "$@"; do python3 -I - $B/$k <<'P'
import sys,os,subprocess
K=sys.argv[1]+'/'
def sel(o,s):
    t=subprocess.run(['llvm-readobj','--symbols',o],capture_output=True,text=True).stdout
    for b in t.split('Symbol {')[1:]:
        if 'Name: %s\n'%s in b: sec=b.split('Section: ')[1].split(' ')[0]; num=b.split('Section: ')[1].split('(')[1].split(')')[0]; break
    else: return None
    for b in t.split('Symbol {')[1:]:
        if 'StorageClass: Static' in b and '(%s)\n'%num in b.split('Section: ')[1].split('\n')[0]+'\n' and 'Selection:' in b: return b.split('Selection: ')[1].split(' ')[0]
    return '?'
H=[l.split('\t') for l in open(K+'HAND.tsv').read().split('\n')[1:] if l]; ren={h[0]:h[2] for h in H if h[0]==h[3] and h[1]!=h[2]}
import re,json
P=json.load(open('LANEROOT/p9_b7/ktm/out/_work/head_pairs.json')); P=P.get('pairs',P)
for a in open(K+'A.txt').read().split():
    if a in ren: continue
    s=P.get(a+'#self'); o,n=K+'hh/%s.obj'%a,K+'no/%s.obj'%a
    if not s or not os.path.exists(o) or not os.path.exists(n): print(a,'NOT CHECKED'); continue
    x,y=sel(o,s),sel(n,s)
    if x!=y: print(K.split('/')[-2],a,s[:90],x,'->',y)
P
done
