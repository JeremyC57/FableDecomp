L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2; S=/tmp/claude-0/s/912842151751/scratchpad
until grep -qE "^(PASSED|STOPPED) C_PSC_1" $L/gates.out; do sleep 5; done
until [ ! -f $L/hold_snc ]; do sleep 5; done
touch $L/wgate.C_SETNONCACHED_1
bash $S/gate_slot.sh nice -n 10 bash $L/tools/wgate_g.sh C_SETNONCACHED_1 >> $L/gates.out 2>&1
