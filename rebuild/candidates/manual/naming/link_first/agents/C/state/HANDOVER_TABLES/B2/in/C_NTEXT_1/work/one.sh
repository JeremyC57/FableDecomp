# one.sh FILE.. : single trials without the trial place (one row at a time), nice 19
S=SCRATCH; N=$S/lanes/CB3/nx1; source $S/wine/env.sh >/dev/null 2>&1; export X
flock -s $S/lanes/head3.lock nice -n 19 bash $N/tr_in.sh $N "$@"
