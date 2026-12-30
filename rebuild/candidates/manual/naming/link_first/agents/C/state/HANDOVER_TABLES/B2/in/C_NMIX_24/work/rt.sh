S=SCRATCH; cd $S/lanes/CD2/x24
flock -s $S/lanes/head4.lock flock $S/lanes/trial4.lock nice -n 19 timeout 550 bash run7.sh "$@" </dev/null 2>&1 | cut -c1-1500; echo RTDONE
