#!/bin/bash
# run_cen.sh LIST N : census of the rows in LIST with N workers (nice), on wt_coord
S=/tmp/claude-0/s/912842151751/scratchpad; source $S/wine/env.sh >/dev/null 2>&1; export S FABLE_ROOT=$S/wt_coord CENSUS_OVERRIDE=$S/census/ovr.json CENSUS_TAG=cn- PYTHONDONTWRITEBYTECODE=1; cd $FABLE_ROOT
[ -f $CENSUS_OVERRIDE ] || unset CENSUS_OVERRIDE
for w in $(seq 0 $(($2-1))); do nice -n 5 python3 $S/census/drv.py $w $2 $1 > $S/census/logs/cn-$w.out 2>&1 & done; wait; tail -n2 $S/census/logs/cn-*.out
