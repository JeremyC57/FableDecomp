#!/bin/bash
# hdrpre_kit.sh KIT LST: hdrpre.sh on the headers of k/KIT.patch and newhdr.txt (base kits of k/KIT/base.lst applied first on both sides): rows outside LST whose preprocessed text changes. Must give 0. Run before every build.
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; K=${1:?}; X=$L/pm/hpk_$K; rm -rf "${X:?}"; mkdir -p $X/i
python3 - $K $X <<'P'
import os,sys,subprocess,re
K,X=sys.argv[1:]; L=os.environ["L"]; W=os.environ["W"]; b=f"{L}/k/{K}/base.lst"; kits=os.environ["BASEKITS"].split() if os.environ.get("BASEKITS") else open(b).read().split() if os.path.exists(b) else []   # BASEKITS="KIT..." in the environment goes before base.lst
if kits: print('NOTE base kits',*kits,'are part of the text')
for k in kits+[K]:
    t=open(f'{L}/k/{k}.patch',encoding='latin-1',newline='').read(); ps=re.split(r'(?m)^(?=diff --git )',t); ps=[p for p in ps if re.match(r'diff --git a/rebuild/include/',p)]
    for p in ps:
        f=re.match(r'diff --git a/(\S+)',p)[1]; d=f'{X}/t/{f}'
        if not os.path.exists(d):
            os.makedirs(os.path.dirname(d),exist_ok=True); r=subprocess.run(['git','-C',W,'show','origin/FullDecomp-C:'+f],capture_output=True)
            if r.returncode==0: open(d,'wb').write(r.stdout)
    if ps:
        open(X+'/h.patch','w',encoding='latin-1',newline='').write(''.join(ps)); r=subprocess.run(['git','apply','--whitespace=nowarn',X+'/h.patch'],cwd=X+'/t',capture_output=True,text=True)
        if r.returncode: print('APPLY FAILED',k,r.stderr[:300])
    n=f'{L}/k/{k}/newhdr.txt'
    if os.path.exists(n) and open(n).read().split():
        q=open(n).read().split()
        for h in q[1:]: d=f'{X}/t/rebuild/include/{h}'; os.makedirs(os.path.dirname(d),exist_ok=True); open(d,'wb').write(open(f'{q[0]}/{h}','rb').read())
P
cat $2 $(for b in ${BASEKITS:-$(cat $L/k/$K/base.lst 2>/dev/null)}; do echo $L/pm/pt_$b.lst; done) > $X/rows.lst; find $X/t -type f | wc -l; bash $L/v12/one03/t/hdrpre.sh $K $X/rows.lst $X/t/rebuild/include
