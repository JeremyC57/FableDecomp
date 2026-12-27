source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; cd $L/v12/bc
for a in $(cat own.lst); do [ -f obj/$a.obj ] || ERR=4 bash comp.sh $a; done > comp.log 2>&1; echo COMPEND >> comp.log
