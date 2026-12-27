#!/bin/bash
# run_cen_w.sh LIST: research/run_cen.sh with two workers, but on $W (a tree with a local base commit whose rows have not landed yet) in place of wt_coord; same drv.py, same cache (entries are keyed by the text of the source)
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; [ $(wc -l < "$1") -le 200 ] || { echo "more than 200 rows"; exit 1; }
export S FABLE_ROOT=$W CENSUS_OVERRIDE=$S/census/ovr.json CENSUS_TAG=cb1- PYTHONDONTWRITEBYTECODE=1; [ -f $CENSUS_OVERRIDE ] || unset CENSUS_OVERRIDE; cd $W
for w in 0 1; do nice -n 5 python3 $S/census/drv.py $w 2 $1 > $S/census/logs/cb1-$w.out 2>&1 & done; wait; tail -n 2 $S/census/logs/cb1-*.out
