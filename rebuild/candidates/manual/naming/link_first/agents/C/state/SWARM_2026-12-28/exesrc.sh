#!/bin/bash
# exesrc.sh KIT : for a kit of the second machine: compiles ALL rows of its stage HERE (first half of stagecheck.sh, stage laid over HEAD) and compares them with Fable.exe (exekit.sh). Nothing of the other machine but the sources is used.
S=/tmp/claude-0/s/912842151751/scratchpad; source $S/wine/env.sh >/dev/null 2>&1; K=$1; OV=$S/research/gs/ovx_$1; rm -rf "${OV:?}"; mkdir -p $OV; cp -r $S/wt_coord/rebuild/include $OV/include; cp -r $S/codex_review/kits/$1/stage/rebuild/include/. $OV/include/ 2>/dev/null; cp -r $S/codex_review/kits/$1/stage/rebuild/src $OV/src 2>/dev/null; export FABLE_HDR_OVERLAY=$OV/include; export S K N=9999 FABLE_ROOT=$S/wt_coord W=$S/wt_coord L=$S/research/gs/exe_$1 CENSUS_CACHE=$S/census/cache PYTHONPATH=$S/lanes/CB1/t; rm -rf $L; mkdir -p $L; cd $W
python3 - <<'P'
import os,random,glob,re,subprocess,lib
from concurrent.futures import ThreadPoolExecutor
S,K,L,W=(os.environ[x] for x in 'SKLW'); st=f'{S}/codex_review/kits/{K}/stage/rebuild/src/compiled'
F=sorted(glob.glob(st+'/*/*/*.cpp')); random.seed(); A=os.environ.get('ROWS','').split(); R=[f for f in F if f[-12:-4] in A] or random.sample(F,min(int(os.environ['N']),len(F))); lib.cat()
T={}   # the row's `Compiler` (toolset): the kit's own edit, else HEAD's catalog; without it rtm-vs2003 rows compile with other STL headers (C_NHEAD_3, 29 Dec 16:40)
E={}   # the kit's own CompilerFlags edits: the catalog of this tree does not have them yet
c=f'{S}/codex_review/kits/{K}/CATALOG_EDITS.tsv'
if os.path.exists(c):
    for l in open(c):
        q=l.rstrip('\n').split('\t')
        if len(q)>3 and q[1]=='CompilerFlags': E[q[0]]=q[3]
        if len(q)>3 and q[1]=='Compiler': T[q[0]]=q[3]
ps=open(W+'/rebuild/build_candidates.ps1',errors='replace').read()
for b in ps.split('[pscustomobject]@{')[1:]:
    m=re.search(r"\bCompiler *= *'([^']*)'",b.split('\n    }')[0]); a=re.search(r"\bAddress *= *'([^']*)'",b)
    if m and a: T.setdefault(a.group(1),m.group(1))
NW={}   # rows that are new in the kit: HEAD's catalog does not have them; their flags and toolset stand in NEW_ROWS.tsv (C_NR407_5, 30 Dec)
nf=f'{S}/codex_review/kits/{K}/NEW_ROWS.tsv'
if os.path.exists(nf):
    for l in open(nf):
        q=l.rstrip('\n').split('\t')
        if len(q)>9 and len(q[0])==8:
            NW[q[0]]=q[8]
            if q[9]: T.setdefault(q[0],q[9])
def fl(a):
    old=NW[a] if a in NW and a not in lib.cat() else lib.flags(a)
    if a not in E: return old
    return E[a].split() if isinstance(old,(list,tuple)) else E[a]
def one(f):
    a=f[-12:-4]; g=fl(a); g=g.split() if isinstance(g,str) else g
    return a,subprocess.run(['python3','-I',lib.LT+'/c32x/fx/cc.py',f,f'{L}/{a}.obj']+[x for x in g if x not in('/O2','/Oy','/W3','none','(none)')],capture_output=True,cwd=W,env=dict(os.environ,C32X_TOOLSET=T.get(a,''))).returncode
# rows of rows.txt whose own source does not change (thin rows of a changed host): HEAD's source, laid beside a copy of the kit's sources, so that its #include finds the kit's host
rt=f'{S}/codex_review/kits/{K}/rows.txt'; want=[x for x in open(rt).read().split() if len(x)==8] if os.path.exists(rt) else []; have={f[-12:-4] for f in F}; miss=[] if A else [x for x in want if x not in have]
if miss:
    import shutil; TS=f'{S}/research/gs/ovx_{K}'; os.makedirs(TS+'/src',exist_ok=True)   # line 3 has put the kit's sources there
    for x in miss:
        h=subprocess.run(['git','ls-files',f'rebuild/src/*{x}.cpp'],capture_output=True,text=True,cwd=W).stdout.split()
        if len(h)!=1: print('no one HEAD source for',x,h); continue
        d=TS+'/'+h[0][len('rebuild/'):]; os.makedirs(os.path.dirname(d),exist_ok=True); shutil.copy(W+'/'+h[0],d); R.append(d)
    print('rows with HEAD\'s own source',miss)
with ThreadPoolExecutor(2) as x: r=list(x.map(one,R))
print('toolsets',{a:T[a] for a,_ in r if a in T}); print(K,'random rows',len(r),[a for a,_ in r],'not compiled',[a for a,c in r if c])
if [a for a,c in r if c]: print('STOP stagecheck: rows that did not compile, so no copy of them was read',[a for a,c in r if c]); raise SystemExit(3)
P
rc=$?; [ $rc = 0 ] || { echo "STOP stagecheck $K: COPIES DIFFERENT, NEW ? (rc $rc)"; rm -rf "${OV:?}"; exit 3; }
rm -rf "${OV:?}"; bash $S/research/exekit.sh $K $L | tail -8; tail -1 $S/research/rd_$K/exe.out; rm -rf "${L:?}"
