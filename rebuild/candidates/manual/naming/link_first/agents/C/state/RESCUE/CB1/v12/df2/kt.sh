source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=C_DISKFILE_2; cd $W
flock $S/lanes/trial.lock nice -n 19 python3 $L/t/ktrial.py $N $L/v12/$N.lst; nice -n 19 bash $L/t/kchecks.sh $N $L/v12/$N.lst; echo KTEND
