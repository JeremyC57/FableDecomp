source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh; exec 9> $L/W.lock; flock 9
APPLY=$L/tools/apply_cp2.py bash $L/tools/mkkit.sh C_COUNTEDPTR_2 $L/w_C_COUNTEDPTR_2 $(cat $L/cp2_all.txt) > $L/C_COUNTEDPTR_2.build.log 2>&1
cd $W; git checkout -q -- rebuild; git clean -fdq rebuild tools ghidra_out; echo CP2DONE
