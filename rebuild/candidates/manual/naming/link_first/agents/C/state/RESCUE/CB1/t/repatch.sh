#!/bin/bash
# repatch.sh KIT FOLDER: writes k/KIT.patch again from a changed trial folder and keeps the file parts that only the old patch has (unwind rows, rows of other folders); then patchfresh
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; K=${1:?}; D=$L/v12/${2:?}; H=$(ls -d $L/v12/kt/head_*); [ -f $D/all.lst ] || { echo "no folder $D"; exit 1; }; cd $W; cp $L/k/$K.patch $L/pm/$K.old.patch
E=; for h in $(cd $D/inc; ls */*.h); do [ -f $H/rebuild/include/$h ] && E="$E $h"; done; bash $L/t/mkpatch2.sh $K $D/all.lst $D $E | tail -n 1
python3 - $L/pm/$K.old.patch $L/k/$K.patch <<'P'
import re,sys
o,n=[open(p,newline='').read() for p in sys.argv[1:]]
sp=lambda t:[x for x in re.split(r'(?m)^(?=diff --git )',t) if x]
have={x.split('\n')[0] for x in sp(n)}; s=[x for x in sp(o) if x.split('\n')[0] not in have]
for x in s: print('kept',x.split('\n')[0].split('/')[-1])
open(sys.argv[2],'w',newline='').write(n+''.join(s)); print('parts old',len(sp(o)),'new',len(sp(n))+len(s))
P
bash $L/t/patchfresh.sh $K | tail -n 2
