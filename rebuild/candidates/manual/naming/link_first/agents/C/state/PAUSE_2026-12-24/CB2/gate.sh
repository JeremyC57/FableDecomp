# gate.sh KIT : waits for my gate tree FIRST (GQ.lock), then takes a slot of gate_slot.sh, so that a waiting gate of mine never holds a slot
L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2; S=/tmp/claude-0/s/912842151751/scratchpad; K=$1; touch $L/wgate.$K
exec 8> $L/GQ.lock; flock 8
while ! flock -n $L/G.lock true; do sleep 20; done
bash $S/gate_slot.sh nice -n 10 bash $L/tools/wgate_g.sh $K 8>&-
