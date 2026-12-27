S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2
until grep -q VTALL_DONE $L/r/vtall.log; do sleep 10; done
bash $L/tools/hk.sh C_IPTR_1 > $L/r/hk1.log 2>&1; bash $L/r/mini.sh C_IPTR_1 > $L/r/C_IPTR_1/mini.log 2>&1
bash $L/tools/hk.sh C_IPTR_2 > $L/r/hk2.log 2>&1; bash $L/r/mini.sh C_IPTR_2 > $L/r/C_IPTR_2/mini.log 2>&1; echo AFTER_DONE
