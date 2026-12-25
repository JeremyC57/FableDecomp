source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; D=$L/v12/pk
flock $S/lanes/trial.lock nice -n 19 python3 $D/comp.py > $D/comp.log 2>&1; echo "exit $?" >> $D/comp.log
