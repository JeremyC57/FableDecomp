#!/bin/bash
# exesrc.sh KIT : for a kit of the second machine: compiles ALL rows of its stage HERE (first half of stagecheck.sh, stage laid over HEAD) and compares them with Fable.exe (exekit.sh). Nothing of the other machine but the sources is used.
S=/tmp/claude-0/s/912842151751/scratchpad; source $S/wine/env.sh >/dev/null 2>&1; K=$1; OV=$S/research/gs/ovx_$1; rm -rf "${OV:?}"; mkdir -p $OV; cp -r $S/wt_coord/rebuild/include $OV/include; cp -r $S/codex_review/kits/$1/stage/rebuild/include/. $OV/include/ 2>/dev/null; cp -r $S/codex_review/kits/$1/stage/rebuild/src $OV/src 2>/dev/null; export FABLE_HDR_OVERLAY=$OV/include; export S K N=9999 FABLE_ROOT=$S/wt_coord W=$S/wt_coord L=$S/research/gs/exe_$1 CENSUS_CACHE=$S/census/cache PYTHONPATH=$S/lanes/CB1/t; rm -rf $L; mkdir -p $L; cd $W
python3 - <<'P'
import os,random,glob,lib
from concurrent.futures import ThreadPoolExecutor
S,K,L,W=(os.environ[x] for x in 'SKLW'); st=f'{S}/codex_review/kits/{K}/stage/rebuild/src/compiled'
F=sorted(glob.glob(st+'/*/*/*.cpp')); random.seed(); A=os.environ.get('ROWS','').split(); R=[f for f in F if f[-12:-4] in A] or random.sample(F,min(int(os.environ['N']),len(F))); lib.cat()
E={}   # the kit's own CompilerFlags edits: the catalog of this tree does not have them yet
c=f'{S}/codex_review/kits/{K}/CATALOG_EDITS.tsv'
if os.path.exists(c):
    for l in open(c):
        q=l.rstrip('\n').split('\t')
        if len(q)>3 and q[1]=='CompilerFlags': E[q[0]]=q[3]
def fl(a):
    old=lib.flags(a)
    if a not in E: return old
    return E[a].split() if isinstance(old,(list,tuple)) else E[a]
def one(f):
    a=f[-12:-4]; return a,lib.cc(os.path.relpath(f,W),f'{L}/{a}.obj',fl(a))[0]
with ThreadPoolExecutor(2) as x: r=list(x.map(one,R))
print(K,'random rows',len(r),[a for a,_ in r],'not compiled',[a for a,c in r if c])
if [a for a,c in r if c]: print('STOP stagecheck: rows that did not compile, so no copy of them was read',[a for a,c in r if c]); raise SystemExit(3)
P
rc=$?; [ $rc = 0 ] || { echo "STOP stagecheck $K: COPIES DIFFERENT, NEW ? (rc $rc)"; rm -rf "${OV:?}"; exit 3; }
rm -rf "${OV:?}"; bash $S/research/exekit.sh $K $L | tail -8; tail -1 $S/research/rd_$K/exe.out; rm -rf "${L:?}"
