#!/usr/bin/env python3
"""hpcheck.py ADDR... : for each row address, is there a census-cache entry for the row's CURRENT source sha in $W, with a '#' self line?
Prints MISS / NOSELF / ok per address; exit 1 if any miss. (Census-refresh guard: a missing entry makes a GATES_PASS hollow.)"""
import os, sys, re, hashlib, subprocess
S=os.environ.get('S','/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad')
W=os.environ.get('W',S+'/wt_cx1'); C=S+'/census/cache'
files=subprocess.run(['git','-C',W,'ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split()
idx={}
for f in files:
    m=re.search(r'_([0-9a-f]{8})\.cpp$',f)
    if m: idx.setdefault(m.group(1),[]).append(f)
bad=0
for a in [x.lower() for x in sys.argv[1:]]:
    fs=idx.get(a)
    if not fs: print(a,'NOROW'); continue
    for f in fs:
        h=hashlib.sha1(open(os.path.join(W,f),'rb').read()).hexdigest(); p=f'{C}/{a}.{h}.tsv'
        if not os.path.exists(p): print(a,'MISS',h[:10]); bad=1; continue
        s=[l for l in open(p) if l.startswith('#\t')]
        if not s: print(a,'NOSELF',h[:10]); bad=1
        else: print(a,'ok',s[0].rstrip('\n').split('\t')[-1])
sys.exit(bad)
