#!/bin/bash
# table_dry.sh : P4B_R7FIX table-only tracker dry run on a clean worktree: baseline, then reloc_bindings / self_symbols lines of each old
# node-base spelling X respelt to its _Link_type spelling P (HAND_raw.tsv pairs), tracker again; moves in td/tracker_dry.txt
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; R=$S/p4b/r7fix; L=$R/td; W=$S/wt_p4b10
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$W; cd $W; echo FABLE_ROOT=$FABLE_ROOT
git checkout -q -- rebuild; git status --porcelain -- rebuild | head -3
mkdir -p $L; rm -rf $L/*
python3 tools/decomp_pipeline/naming_status.py --out $L/trk0 --dump-rec $L/base.json >/dev/null 2>&1 || { echo BASE_FAIL; exit 1; }
python3 - $R/HAND_raw.tsv <<'PY'
import sys
m={}
for l in open(sys.argv[1]):
    o,x,p=l.rstrip('\n').split('\t'); assert m.get(x,p)==p; m[x]=p
for f,col in (('rebuild/oracles/reloc_bindings.tsv',0),('rebuild/oracles/self_symbols.tsv',1)):
    L=open(f,encoding='utf-8').read().split('\n'); n=0
    for i,l in enumerate(L):
        q=l.split('\t')
        if len(q)>col and q[col] in m: q[col]=m[q[col]]; L[i]='\t'.join(q); n+=1
    open(f,'w',encoding='utf-8').write('\n'.join(L)); print(f,n)
# the kit's self respells: a row's `// Leaf:` line that names X takes P (every landed source; lists them)
import subprocess, re
fs=subprocess.run(['grep','-rlE','^// Leaf: \\?_M_(lower|upper)_bound@','rebuild/src/compiled'],capture_output=True,text=True).stdout.split()
MP=dict(m)
for f in fs:
    t=open(f,encoding='utf-8',newline='').read(); mm=re.search(r'^// Leaf:[ \t]*(\S+)',t,re.M)
    if mm and mm.group(1) in MP:
        open(f,'w',encoding='utf-8',newline='').write(t[:mm.start(1)]+MP[mm.group(1)]+t[mm.end(1):]); print('LEAF',f)
PY
python3 tools/decomp_pipeline/naming_status.py --out $L/trk1 --dump-rec $L/after.json >/dev/null 2>&1 || { echo AFTER_FAIL; exit 1; }
python3 - $L/base.json $L/after.json <<'PY' > $L/tracker_dry.txt
import json, sys
b, a = json.load(open(sys.argv[1])), json.load(open(sys.argv[2]))
st = lambda r: (r or {}).get('status', '-')
mv = {x: (st(b.get(x)), st(a.get(x))) for x in set(b) | set(a) if st(b.get(x)) != st(a.get(x))}
print('moves', len(mv))
for x, v in sorted(mv.items()): print('MOVE', x, v[0], '->', v[1], (a.get(x) or {}).get('n_spellings'), sep='\t')
PY
git checkout -q -- rebuild; cat $L/tracker_dry.txt | head -80; echo TD_DONE
