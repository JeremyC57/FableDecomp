#!/bin/bash
# tests.sh: runs every test that reaches one of the bank headers against new/ (onetest.py; PASS text of the catalog), under trial.lock
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; X=$L/v12/kb2; cd $S/wt_cb4; export FABLE_ROOT=$S/wt_cb4 FABLE_REPO=$S/wt_cb4; mkdir -p $X/tw
python3 $X/runtests.py $(cat $X/tests.lst) ; echo TESTSEND
