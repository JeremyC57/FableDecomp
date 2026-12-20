#!/usr/bin/env python3
"""curbind_rev.py ADDR... : curbind.py against the committed tree REV (default HEAD) of $W, so a dirty worktree does not hide entries
Prints: target  binder_row  spelling  [STALE if the row's current-sha entry is missing]"""
import os, sys, re, hashlib, glob, subprocess
S=os.environ.get('S','/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad')
W=os.environ.get('W',S+'/wt_cx1'); C=S+'/census/cache'
REV=os.environ.get('REV','HEAD'); files=subprocess.run(['git','-C',W,'ls-tree','-r','--name-only',REV,'rebuild/src/compiled'],capture_output=True,text=True).stdout.split()
idx={}
for f in files:
    m=re.search(r'_([0-9a-f]{8})\.cpp$',f)
    if m: idx[m.group(1)]=f
targets=[a.lower() for a in sys.argv[1:]]
cache=os.listdir(C)
byrow={}
for n in cache:
    a,h=n.split('.')[:2]; byrow.setdefault(a,[]).append(h)
def cur(a):
    f=idx.get(a)
    if not f: return None
    return hashlib.sha1(subprocess.run(['git','-C',W,'show',REV+':'+f],capture_output=True).stdout).hexdigest()
for t in targets:
    hits=subprocess.run(['grep','-rlP','\t'+t+'$',C],capture_output=True,text=True).stdout.split()
    rows=sorted(set(os.path.basename(h).split('.')[0] for h in hits))
    print('==',t)
    for r in rows:
        h=cur(r)
        p=f'{C}/{r}.{h}.tsv'
        if h and os.path.exists(p):
            sp=[l.split('\t')[0] for l in open(p) if l.rstrip('\n').endswith('\t'+t)]
            for s in sp: print(f'  {r}\t{s}')
            if not sp: print(f'  {r}\t(current entry no longer binds)')
        else:
            print(f'  {r}\tSTALE (no current-sha entry; src {idx.get(r)})')
