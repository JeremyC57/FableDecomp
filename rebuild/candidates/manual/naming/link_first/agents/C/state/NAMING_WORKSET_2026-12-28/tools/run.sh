#!/bin/bash
# run.sh : counts the wrong copies of all rows, slice by slice; a finished slice (READ ALL in its .out) is not done again; a file `stop` ends it after the slice
. /tmp/claude-0/s/912842151751/scratchpad/tmp1/cps/env.sh; C=$S/tmp1/cps
for l in $C/sl/*.txt; do n=$(basename $l .txt); grep -q '^READ ALL' $C/sl/$n.out 2>/dev/null && continue; [ -e $C/stop ] && break
 python3 $C/batch.py $l $C/o_$n 4 40 > $C/sl/$n.log 2>&1
 python3 $L/uc_count.py --all $C/o_$n $l > $C/sl/$n.tmp 2>> $C/sl/$n.log; mv $C/sl/$n.tmp $C/sl/$n.out; rm -rf "${C:?}/o_$n"; echo "$(date -u +%T) $n $(tail -1 $C/sl/$n.log | cut -c1-120) $(grep -c 'USED by' $C/sl/$n.out)" >> $C/run.log
done; echo "$(date -u +%T) END" >> $C/run.log
