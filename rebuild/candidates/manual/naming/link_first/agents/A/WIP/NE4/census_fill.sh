#!/bin/bash
# census_fill.sh KEEPFOLDER... : census entries at the worktree's HEAD, in the private cache, for the rows of the kits' tsv that have none (respell_batch.py build: "no census cache entry at HEAD"). Marks the folders CENSUS_OWN.
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/NE4.env; C=$L/censusroot/census; cd $W
python3 - "$CENSUS_CACHE" "$C/cache" <<'P'
import os,sys,shutil
a,b=sys.argv[1:]; n=0
for x in set(os.listdir(a))-set(os.listdir(b)): shutil.copy(a+'/'+x,b+'/'+x); n+=1
print('copied from the shared cache:',n)
P
: > $L/censusroot/addr.txt
for f in "$@"; do tail -n +2 $KEEP/$f/NE3_$f.tsv | cut -f1; tail -n +2 $KEEP/$f/HAND.tsv | cut -f1; touch $KEEP/$f/CENSUS_OWN; done | sort -u > $L/censusroot/addr.txt
source $S/wine/env.sh >/dev/null 2>&1; export WINEPREFIX=$S/wine/prefix2 FABLE_ROOT=$W CENSUS_OVERRIDE=$S/census/ovr.json CENSUS_TAG=ne4- PYTHONDONTWRITEBYTECODE=1
S=$L/censusroot nice -n 10 python3 /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/census/drv.py 0 1 $L/censusroot/addr.txt 2>&1 | tail -3
