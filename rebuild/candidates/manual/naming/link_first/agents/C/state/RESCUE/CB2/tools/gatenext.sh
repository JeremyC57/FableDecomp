# gatenext.sh PID KIT : waits for my running gate (process PID) to end, then starts the accepted kit's gate
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2
while kill -0 $1 2>/dev/null; do sleep 10; done; sleep 5
bash $L/gate.sh $2 >> $L/gates.out 2>&1
