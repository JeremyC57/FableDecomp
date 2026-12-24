# gqt.sh PID: after PID ends, gates in wt_cb4_t the first kit of $L/gqt.txt that has $L/ready/KIT and no $L/gated/KIT; one at a time; $L/gqt.stop ends it
L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4; mkdir -p $L/ready $L/gated; while kill -0 $1 2>/dev/null; do sleep 10; done
while [ ! -e $L/gqt.stop ]; do for k in $(cat $L/gqt.txt); do [ -e $L/ready/$k ] && [ ! -e $L/gated/$k ] && { touch $L/gated/$k; bash $L/tools/gates_t.sh $k >> $L/gates_t.log 2>&1; break; }; done; sleep 15; done
