# trun.sh LOG ROW..: tests of rows, end word RTDONE
S=SCRATCH; cd $S/lanes/CD2/nt2; o=$1; shift
nohup flock -s $S/lanes/head4.lock flock $S/lanes/trial4.lock nice -n 19 timeout 1500 bash run7.sh "$@" </dev/null > logs/$o 2>&1; echo RTDONE >> logs/$o
