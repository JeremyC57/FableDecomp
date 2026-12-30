#!/bin/bash
# stagecheck.sh KIT N : compiles N random source rows of a kit's stage (present headers of wt_coord) and reads every copy with a home against Fable.exe
# header folder = all engine headers plus the kit's: a kit header may include a neighbour by its bare name (without that cl never ends)
# the kit's sources stand beside the overlay, so a thin row's ../src/compiled/... finds the kit's unit file first, HEAD's otherwise
S=/tmp/claude-0/s/912842151751/scratchpad; source $S/wine/env.sh >/dev/null 2>&1; K=$1; OV=$S/research/gs/ov_$1; rm -rf "${OV:?}"; mkdir -p $OV; cp -r $S/wt_coord/rebuild/include $OV/include; cp -r $S/codex_review/kits/$1/stage/rebuild/include/. $OV/include/ 2>/dev/null; cp -r $S/codex_review/kits/$1/stage/rebuild/src $OV/src 2>/dev/null; export FABLE_HDR_OVERLAY=$OV/include; export S K N=${2:-12} FABLE_ROOT=$S/wt_coord W=$S/wt_coord L=$S/research/gs/stage_$1 CENSUS_CACHE=$S/census/cache PYTHONPATH=$S/lanes/CB1/t; rm -rf $L; mkdir -p $L; cd $W
python3 - <<'P'
import os,random,glob,re,subprocess,lib
from concurrent.futures import ThreadPoolExecutor
S,K,L,W=(os.environ[x] for x in 'SKLW'); st=f'{S}/codex_review/kits/{K}/stage/rebuild/src/compiled'
F=sorted(glob.glob(st+'/*/*/*.cpp')); random.seed(); A=os.environ.get('ROWS','').split(); R=[f for f in F if f[-12:-4] in A] or random.sample(F,min(int(os.environ['N']),len(F))); lib.cat()
T={}   # the row's `Compiler` (toolset): the kit's own edit, else HEAD's catalog; without it rtm-vs2003 rows compile with other STL headers (C_NHEAD_3, 29 Dec 17:00)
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
with ThreadPoolExecutor(2) as x: r=list(x.map(one,R))
print('toolsets',{a:T[a] for a,_ in r if a in T}); print(K,'random rows',len(r),[a for a,_ in r],'not compiled',[a for a,c in r if c])
if [a for a,c in r if c]: print('STOP stagecheck: rows that did not compile, so no copy of them was read',[a for a,c in r if c]); raise SystemExit(3)
P
rc=$?; [ $rc = 0 ] || { echo "STOP stagecheck $K: COPIES DIFFERENT, NEW ? (rc $rc)"; rm -rf "${OV:?}"; exit 3; }
G=$S/research/gs; python3 - > $S/research/gs/leafhomes.tsv <<'P'
import re,glob,collections
D=collections.defaultdict(set)
for f in glob.glob('rebuild/src/compiled/*/*/*.cpp'):
    m=re.search(r'^// Leaf: *(\?\S+@@\S*)\s*$',open(f,errors='replace').read(6000),re.M)
    if m and '?A0x' not in m[1]: D[m[1]].add(f[-12:-4])
for n,a in sorted(D.items()):
    if len(a)==1: print(min(a),n,sep='\t')
P
export LEAFHOMES=$S/research/gs/leafhomes.tsv; ls $L/*.obj | grep -oE '[0-9a-f]{8}\.obj' | cut -c1-8 > $L.txt; export L=$G
KS=$S/codex_review/kits/$K/SELF_SYMBOLS.tsv; KITBOOK=$S/codex_review/kits/$K KITSELF=$([ -f $KS ] && echo $KS) timeout 400 python3 $G/uc_count.py --all $G/stage_$K $G/stage_$K.txt > $G/stage_$K.out; grep -q "^READ ALL" $G/stage_$K.out || echo "COPIES DIFFERENT, NEW ? INCOMPLETE: the reader broke off on the new objects"; echo "equal used $(grep -c '^EQUAL.* USED$' $G/stage_$K.out), equal unused $(grep -c '^EQUAL.* unused$' $G/stage_$K.out), used and different $(grep "USED by" $G/stage_$K.out | grep -vc NOHOME)"; grep "USED by" $G/stage_$K.out | cut -c1-210; grep "004ab170" $G/stage_$K.out | cut -c1-120 | sort | uniq -c | head -14
# unused copies that differ from their home (a link may take them too; C_CTCTAB_1, 2026-12-25): only those that the landed row does not have already
awk -F"\t" '($5=="unused" || $5 ~ /^USED/) && /DIFF/' $G/stage_$K.out > $G/stage_$K.un0; U=$(cut -f1 $G/stage_$K.un0 | sort -u | tr '\n' ' ')
if [ -n "$U" ]; then H=$G/head_$K; rm -rf $H; mkdir -p $H; ( unset FABLE_HDR_OVERLAY; HH=$H U="$U" python3 - <<'P'
import os,glob,lib
W=os.environ['W']; lib.cat()
for a in os.environ['U'].split():
    f=glob.glob(f"{W}/rebuild/src/compiled/{a[:2]}/{a[2:4]}/*{a}.cpp")
    if f: lib.cc(os.path.relpath(f[0],W),f"{os.environ['HH']}/{a}.obj",lib.flags(a))
P
); echo $U | tr ' ' '\n' > $H.txt; timeout 400 python3 $G/uc_count.py --all $H $H.txt > $H.out; grep -q "^READ ALL" $H.out || echo "COPIES DIFFERENT, NEW ? INCOMPLETE: the reader broke off on the objects of HEAD"; python3 - $G/stage_$K.un0 $H.out <<'P'
import sys
key=lambda l:(l.split('\t')[0],l.split('\t')[-1])
old={key(l) for l in open(sys.argv[2]).read().split('\n') if l.count('\t')>=5}
new=[l for l in open(sys.argv[1]).read().split('\n') if l and key(l) not in old]
print('COPIES DIFFERENT, NEW',len(new)); [print('NEWDIFF',l[:210]) for l in new]
P
rm -rf $H $H.txt $H.out; else echo "COPIES DIFFERENT, NEW 0"; fi
FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe" timeout 100 python3 $S/research/nn/usedcopies.py $G/stage_$K $G/stage_$K.txt 2>&1 | awk -F"\t" '$2=="NONAME"' > $G/stage_$K.nn; echo "NONAME lines $(wc -l < $G/stage_$K.nn)"; cut -c1-260 $G/stage_$K.nn | head -8; [ -n "$KEEP" ] || rm -rf $G/stage_$K
rm -rf "${OV:?}"
