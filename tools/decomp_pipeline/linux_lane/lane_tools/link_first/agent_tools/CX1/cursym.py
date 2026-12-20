#!/usr/bin/env python3
"""cursym.py REGEX : current-sha census entries (row source sha in $W) whose self or any reference matches REGEX.
Prints: row  kind(self|ref)  spelling  target"""
import os,sys,re,hashlib,subprocess
S=os.environ['S']; W=os.environ.get('W',S+'/wt_cx1'); C=S+'/census/cache'
files=subprocess.run(['git','-C',W,'ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split()
idx={}
for f in files:
    m=re.search(r'_([0-9a-f]{8})\.cpp$',f)
    if m: idx[m.group(1)]=f
rx=sys.argv[1]
hits=subprocess.run(['grep','-rlP',rx,C],capture_output=True,text=True).stdout.split()
for p in sorted(hits):
    a,h=os.path.basename(p).split('.')[:2]
    f=idx.get(a)
    if not f: print(a,'NOROW'); continue
    cur=hashlib.sha1(open(os.path.join(W,f),'rb').read()).hexdigest()
    if cur!=h:
        if not os.path.exists(f'{C}/{a}.{cur}.tsv'): print(a,'STALE',os.path.basename(p))
        continue
    for i,l in enumerate(open(p)):
        c=l.rstrip('\n').split('\t')
        if i==0:
            if re.search(rx,c[-1]): print(a,'self',c[-1],c[1])
        elif re.search(rx,c[0]): print(a,'ref',c[0],c[1] if len(c)>1 else '')
