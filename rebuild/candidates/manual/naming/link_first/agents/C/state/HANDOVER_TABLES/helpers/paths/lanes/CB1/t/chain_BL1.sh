#!/bin/bash
# gates C_BANK_LISTS_1, then C_LIPSYNC_1, in headtree; the second only after passed.sh of the first is possible (GATES_PASS), its Gate line is written here
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1
bash $L/t/gateh.sh C_BANK_LISTS_1; grep -q GATES_PASS $L/C_BANK_LISTS_1.land_check.log || { echo CHAIN END; exit; }
bash $L/t/passed.sh C_BANK_LISTS_1 $L/headtree; bash $L/t/gateh.sh C_LIPSYNC_1; echo CHAIN END
