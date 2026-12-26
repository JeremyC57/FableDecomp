#!/bin/bash
# census_fill.sh KEEPFOLDER... : (after NE4) census entries at the worktree's HEAD, in ED1's private cache, for the rows of the kits' tsv that have none. Clean tree only.
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED4.env; export GATE_JOBS=1 ORPHAN_JOBS=1; C=$L/censusroot/census; mkdir -p $C/cache $C/logs $C/work; cd $W
python3 - "$CENSUS_CACHE" "$C/cache" <<'P'
import os,sys,shutil
a,b=sys.argv[1:]; n=0
for x in set(os.listdir(a))-set(os.listdir(b)): shutil.copy(a+'/'+x,b+'/'+x); n+=1
print('copied from the shared cache:',n)
P
for f in "$@"; do cat $KEEP/$f/rows.txt $KEEP/$f/EXTRA_CENSUS.txt 2>/dev/null; done | sort -u > $L/censusroot/addr.txt
export FABLE_ROOT=$W CENSUS_OVERRIDE=$S/census/ovr.json CENSUS_TAG=ed4- PYTHONDONTWRITEBYTECODE=1
D=$S; S=$L/censusroot nice -n 10 python3 $D/census/drv.py 0 1 $L/censusroot/addr.txt 2>&1 | tail -3
