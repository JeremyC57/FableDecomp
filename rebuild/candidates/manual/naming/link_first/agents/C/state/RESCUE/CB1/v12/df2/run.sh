source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; cd $L/v12/df2
for a in "$@"; do rm -f obj/$a.obj; echo "## $a"; ERR=8 flock $S/lanes/trial.lock bash comp.sh $a; [ -f obj/$a.obj ] && timeout 60 python3 own.py $a; done; echo RUNEND
