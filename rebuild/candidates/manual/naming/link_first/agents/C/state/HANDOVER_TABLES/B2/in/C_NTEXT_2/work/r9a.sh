. ./env.sh; flock -s $S/lanes/head4.lock flock $S/lanes/trial4.lock nice -n 19 bash run7.sh 006dd740; . ./env.sh; python3 ctl3.py 006dd740; echo A_DONE
