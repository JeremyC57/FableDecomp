# waits for the first gate of C_KRAKEN_1, then the second root path
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=C_KRAKEN_1
while [ -e $L/wgate.$K ]; do sleep 15; done
grep -q "KIT_${K}_GATES_PASS" $L/$K.land_check.log && [ -s $S/codex_review/kits/$K/logs/GATED_AT.txt ] || { echo "KR2 STOP: first gate not passed"; exit 1; }
touch $L/wgate.$K; bash $S/gate_slot.sh nice -n 8 bash $L/tools/wgate_w.sh $K >> $L/gates.out 2>&1; echo "KR2 DONE $(date +%T)"
