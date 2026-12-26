#!/bin/bash
# cmp.sh: rows whose preprocessed text differs between base/ (C_BANK_CLASS_1's tree) and new/ (this kit's), then both compiled at the same path and compared. Under trial.lock, nice 19, one job.
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; X=$L/v12/kb2; cd $X/base
[ -f $X/reach.rows ] || { sed "s#/pm/bc2.rows#/v12/kb2/reach.rows#" $L/pm/reachh.py > $X/reachh.py; python3 $X/reachh.py > $X/reach.out 2>&1; }
python3 $X/diffrows.py > $X/diff.rows
wc -l $X/reach.rows $X/diff.rows; python3 $X/objs.py; echo KB2END
