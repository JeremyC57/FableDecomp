#!/bin/bash
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; X=$L/v12/kb2; cd $S/wt_cb4; export FABLE_ROOT=$S/wt_cb4 FABLE_REPO=$S/wt_cb4
python3 $X/runtests.py $(cat $X/tests2.lst); echo TESTS2END; cd $X/base; python3 $X/diffrows.py > $X/diff_all.rows; wc -l $X/diff_all.rows; echo CNTEND
