L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB3
while kill -0 32280 2>/dev/null; do sleep 5; done
tail -1 $L/C_SLOTNAMES_1.land_check.log; tail -1 $L/C_SLOTNAMES_1.land_check.log | grep -q GATES_PASS && rm -rf $L/run_C_SLOTNAMES_1
bash $L/tools/gates.sh C_SCRIPTTAB_01 C_RESLOT_1
