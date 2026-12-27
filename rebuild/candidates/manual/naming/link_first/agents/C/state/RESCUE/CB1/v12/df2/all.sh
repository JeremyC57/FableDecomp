source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; cd $L/v12/df2
for a in $(cat $L/v12/C_DISKFILE_2.lst); do timeout 60 python3 own.py $a | tail -1 | cut -c1-120; timeout 100 bash vt.sh $a 2>&1 | grep "GATE2\|0122d06c" | cut -c1-150; done; echo ALLEND
