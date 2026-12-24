#!/bin/bash
# inclproof.sh PATCH OUT HEADER...: all landed rows (source or test) that reach one of the HEADERs are preprocessed with HEAD's headers and with HEAD + the header part of PATCH; needs the n.sh env
set -u; PT=$1; OUT=$2; shift 2; Q=${L:?}/eq_$$; mkdir -p $Q/new; cd $Q
G="env -u GIT_WORK_TREE -u GIT_INDEX_FILE git --git-dir=$GIT_DIR"
$G archive HEAD rebuild/include rebuild/build_candidates.ps1 | tar -x; cp -r rebuild/include new/; mkdir -p new/rebuild; mv new/include new/rebuild/include
(cd new; GIT_DIR=/dev/null env -u GIT_DIR -u GIT_WORK_TREE -u GIT_INDEX_FILE git apply --include='rebuild/include/*' $PT) || exit 3
printf '%s\n' "$@" > want; python3 - <<'P'
import os,re,subprocess
g=lambda *a: subprocess.run(['env','-u','GIT_WORK_TREE','-u','GIT_INDEX_FILE','git','--git-dir='+os.environ['GIT_DIR'],*a],capture_output=True,text=True,errors='replace').stdout
want=set(open('want').read().split()); I={}
for l in g('grep','-hoE','^ *# *include *"[^"]+"','HEAD','--','rebuild/include').split('\n'): pass
def edges(p):
    E={}
    for l in g('grep','-oE','# *include *["<][^">]+[">]','HEAD','--',p).split('\n'):
        m=re.match(r'HEAD:([^:]+):# *include *["<]([^">]+)',l)
        if m: E.setdefault(m.group(1),set()).add(m.group(2))
    return E
E=edges('rebuild/include'); need={('rebuild/include/'+w) for w in want}
def tgt(f,x):
    c=os.path.normpath('rebuild/include/'+x); d=os.path.normpath(os.path.dirname(f)+'/'+x); return {c,d}
ch=True
while ch:
    ch=False
    for f,s in E.items():
        if f not in need and any(tgt(f,x)&need for x in s): need.add(f); ch=True
R=edges('rebuild/src'); 
for k,v in edges('rebuild/tests').items(): R[k]=v
hit={f for f,s in R.items() if any(tgt(f,x)&need for x in s)}
src={f for f in hit if '/src/' in f}
ch=True
while ch:
    ch=False
    for f,s in R.items():
        if f not in hit and any(tgt(f,x)&hit for x in s): hit.add(f); ch=True
open('files','w').write('\n'.join(sorted(hit))); a=sorted({m for f in hit for m in re.findall(r'_([0-9a-f]{8})(?:_test)?\.cpp$',f)}); open('rows','w').write('\n'.join(a)); print('includers: headers',len(need)-len(want),'files',len(hit),'rows',len(a))
P
[ -s files ] || { echo "no includers"; rm -rf "${Q:?}"; exit 0; }
$G archive HEAD rebuild/src rebuild/tests | tar -x
python3 $LT/lane_merge/equiv_check.py rebuild/include new/rebuild/include $OUT rows; wc -l < $OUT; cd ${L:?}; rm -rf "${Q:?}"
