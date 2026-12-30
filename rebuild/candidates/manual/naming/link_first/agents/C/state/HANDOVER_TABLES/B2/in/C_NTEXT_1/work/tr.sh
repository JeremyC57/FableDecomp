# tr.sh FILES.. : trials (file name begins with the row); X=show for a diff
S=SCRATCH; N=$S/lanes/CB3/nx1; source $S/wine/env.sh >/dev/null 2>&1; export X
flock -s $S/lanes/head3.lock bash $S/swarm/trial.sh bash $N/tr_in.sh $N "$@"
