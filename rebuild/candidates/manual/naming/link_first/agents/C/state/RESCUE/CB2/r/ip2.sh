S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2
bash $L/r/trn19.sh C_IPTR_2 z3.out 007446b0 0078e820 00793d20 0079fe90 00911630 0094dac0 009432c0 00952e80 00968bc0 00967650 0096c2e0 00962c10 00963640 0097b900
nice -n 19 bash $L/tools/hk.sh C_IPTR_2 > $L/r/hk2.log 2>&1
nice -n 19 bash $L/r/mini.sh C_IPTR_2 > $L/r/C_IPTR_2/mini.log 2>&1
nice -n 19 bash $L/tools/ktest.sh C_IPTR_2
echo IP2_DONE >> $L/r/C_IPTR_2/mini.log
