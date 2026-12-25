source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; D=$L/v12/pk
for i in $(seq 1 400); do flock -n -E 99 $S/lanes/trial.lock nice -n 19 python3 $D/comp.py > $D/comp.log 2>&1; r=$?; [ $r = 99 ] || break; sleep 30; done; echo "exit $r" >> $D/comp.log
