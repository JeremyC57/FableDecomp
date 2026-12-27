#!/bin/bash
# tests3.sh: every test of the kit's rows on the tree with the kit; ends TESTS3END
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; X=$L/v12/kb2; cd $S/wt_cb4; export FABLE_ROOT=$S/wt_cb4 FABLE_REPO=$S/wt_cb4
python3 $X/runtests.py $(cat $X/tests3.lst); echo TESTS3END
