#!/bin/bash
# s6b2.sh KIT BASEKIT OUTROWS...: gate step 6b (strongdef_check.py) for KIT without the rows OUTROWS, on a tree where BASEKIT's patch is HEAD (a local throwaway commit in W); the kit's stage without those rows; no T3_ADD.tsv, no DIFFCOPY_REF.tsv
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=${1:?}; B=${2:?}; shift 2; X="$*"; O=$L/s6b2_$N; rm -rf "${O:?}"; mkdir -p $O/out/own_head $O/kit; cd $W
git reset -q; git checkout -q -- .; git clean -fdq rebuild ghidra_out; git checkout -q --detach origin/FullDecomp-C; git apply --index $L/k/$B.patch || exit 1
git commit -qm "fix: $B applied for a trial of step 6b (local, never pushed)

Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/session_011aNt1Zsou47mBorH99JJjo"; git log --oneline -1
cp $KITS/$N/*.tsv $KITS/$N/*.txt $O/kit/; rm -f $O/kit/T3_ADD.tsv $O/kit/DIFFCOPY_REF.tsv
grep -vxE "$(echo $X | tr ' ' '|')" $KITS/$N/rows.txt > $O/kit/rows.txt
python3 - $O <<'P'
import os,re,subprocess,sys
from concurrent.futures import ThreadPoolExecutor
O=sys.argv[1]; C={}
for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read().replace('\r',''),re.S):
    k=dict(re.findall(r"(\w+) = '([^']*)'",b)); C[k.get('Address','').lower()]=k
R=open(O+'/kit/rows.txt').read().split()
def one(a):
    if a not in C: return ''
    o=O+'/out/own_head/%s.obj'%a; f=[x for x in C[a].get('CompilerFlags','').split() if x not in('/O2','/Oy','/W3')]
    subprocess.run(['nice','-n','19','python3','-I','tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py','rebuild/src/compiled/'+C[a]['Source'],o]+f,capture_output=True); return a if not os.path.exists(o) else ''
with ThreadPoolExecutor(2) as e: bad=[x for x in e.map(one,R) if x]
print('head objects',len(R),'failed',bad)
P
python3 - $O/kit $KITS/$N $X <<'P'
import sys,os,shutil,re
K,F,*X=sys.argv[1:]
for f in ('rows.txt','SELF_SYMBOLS.tsv','OPTION_S.tsv','LEAFEQ.tsv'):
    p=K+'/'+f
    if os.path.exists(p): t=open(p).read().splitlines(1); open(p,'w').write(''.join(l for l in t if l.split('\t')[0].strip() not in X))
n=0
for l in open(F+'/FILES.tsv').read().splitlines():
    q=l.split('\t')
    if len(q)>3 and q[3].startswith('stage/') and not any(x in q[0] for x in X): os.makedirs(os.path.dirname(q[0]),exist_ok=True); shutil.copy(F+'/'+q[3],q[0]); n+=1
print('stage files',n)
P
[ $(wc -l < $O/kit/NEW_ROWS.tsv) -gt 1 ] && python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/apply_new_rows.py $O/kit/NEW_ROWS.tsv
python3 - $O <<'P'
import os,re,subprocess,sys
from concurrent.futures import ThreadPoolExecutor
O=sys.argv[1]; C={}; W=os.environ['W']; L=os.environ['L']
for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read().replace('\r',''),re.S):
    k=dict(re.findall(r"(\w+) = '([^']*)'",b)); C[k.get('Address','').lower()]=k
R=open(O+'/kit/rows.txt').read().split()
def one(a):
    d='%s/out/lv/%s/%s/%s'%(O,a[:2],a[2:4],a); os.makedirs(d,exist_ok=True); f=[x for x in C[a].get('CompilerFlags','').split() if x not in('/O2','/Oy','/W3')]; s='rebuild/src/compiled/'+C[a]['Source']
    r=subprocess.run(['nice','-n','19','python3','-I','tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',s,d+'/%s.obj'%a]+f,capture_output=True,text=True); return a if not os.path.exists(d+'/%s.obj'%a) else ''
with ThreadPoolExecutor(2) as e: bad=[x for x in e.map(one,R) if x]
print('new objects',len(R),'failed',bad)
P
git status --short | wc -l
CENSUS_CACHE=$CENSUS_CACHE GATE_JOBS=2 nice -n 19 python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/strongdef_check.py $O/kit $O/out $(cat $O/kit/rows.txt) > $O/step6b.txt 2>&1; echo "exit $?" >> $O/step6b.txt; echo S6B2END
