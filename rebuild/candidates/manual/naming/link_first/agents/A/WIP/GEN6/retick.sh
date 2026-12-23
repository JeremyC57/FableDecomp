#!/bin/bash
# retick.sh: put the edits of GEN_TICK_1 on the landed text of the sound kit (that kit gave 00c1c110 and 01212460 their own leaf and flags lines)
cd $W; $L/unnew.sh $KEEP/GEN_OPEN_1/edits.patch; git fetch -q; git checkout -q --detach origin/FullDecomp; git log --oneline -1; D=$KEEP/GEN_TICK_1; cp $D/edits.patch $KEEP/old/GEN_TICK_1_edits_v1.patch
patch -p1 --no-backup-if-mismatch < $D/edits.patch || { git checkout -q -- rebuild; exit 1; }
python3 - <<'P'
import subprocess,re
for a in '00c1c110 00c092d0 00c15c70 01212460 01210b6c 01211c18'.split():
    p=subprocess.run(['git','ls-files','rebuild/src/compiled/*_%s.cpp'%a],capture_output=True,text=True).stdout.split()[0]; t=open(p,newline='').read(); L=t.split('\n')
    lf=[i for i,l in enumerate(L) if l.startswith('// Leaf:')]; fl=[i for i,l in enumerate(L) if l.startswith('// Flags:')]
    for k in sorted(set(lf[:-1]+fl[:-1]),reverse=True): del L[k]   # the lines in front, before the row's own ones
    open(p,'w',newline='').write('\n'.join(L)); print(a,[l[:110] for l in L if l.startswith(('// Leaf','// Flags'))])
P
git status --short | head -20; git diff -- rebuild > $D/edits.patch; git checkout -q -- rebuild; git apply --check $D/edits.patch && echo RETICK_OK
