. /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh
until grep -qE "^(PASSED|STOPPED) C_COMP_1" $L/gates.out; do sleep 5; done
touch $L/wgate.C_STLOPTIN_1; exec bash $S/gate_slot.sh nice -n 10 bash $L/tools/wgate_g.sh C_STLOPTIN_1
