# gq.sh KIT.. : full gates in wt_cb2_g one after the other, each through the slot; a kit starts when no other gate of mine is open
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2
for K in "$@"; do
 while ls $L/wgate.[A-Z]* >/dev/null 2>&1; do sleep 10; done
 exec 6> $L/run_$K.lock; flock 6   # not beside the pre-check of the same kit (both use run_KIT)
 touch $L/wgate.$K; bash $S/gate_slot.sh nice -n 8 bash $L/tools/wgate_g.sh $K >> $L/gates.out 2>&1
done
