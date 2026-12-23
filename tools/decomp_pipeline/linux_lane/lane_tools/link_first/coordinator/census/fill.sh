#!/bin/bash
# fill.sh [N]: fill the census cache for every landed row that has no entry at wt_census's HEAD, N workers (default 4), detached
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; C=$S/census; W=$S/wt_census; N=${1:-4}
source $S/wine/env.sh >/dev/null 2>&1; export S FABLE_ROOT=$W CENSUS_OVERRIDE=$C/ovr.json CENSUS_TAG=fill- PYTHONDONTWRITEBYTECODE=1; cd $W
for w in $(seq 0 $((N-1))); do nice -n 5 setsid nohup python3 $C/drv.py $w $N > $C/logs/fill-$w.out 2>&1 < /dev/null & done
