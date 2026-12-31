#!/bin/bash
# hdrpre.sh NAME LST INCROOT: gate step 4b before the build: every header below INCROOT (as rebuild/include) against HEAD for all rows outside LST
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; export HP=$L/hdrpre; N=${1:?}; rm -rf "${L:?}/hdrpre/${N:?}"; mkdir -p $HP/$N/stage/rebuild/include; cp -r $3/. $HP/$N/stage/rebuild/include/; cat $2 > $HP/$N/rows.txt; cd $S/wt_coord; nice -n 19 python3 -B $L/v12/one03/t/hdrpre.py $N 1
