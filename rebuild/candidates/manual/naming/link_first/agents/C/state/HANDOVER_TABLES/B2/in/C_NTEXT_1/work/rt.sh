# rt.sh OBJDIR ROW.. : tests and error control
S=SCRATCH; L=$S/lanes/CB3; source $S/wine/env.sh >/dev/null 2>&1; cd $L/nx1; O=$1; shift
flock -s $S/lanes/head3.lock bash $S/swarm/trial.sh python3 -B $L/nx1/rt.py C_NTEXT_1 $O "$@"
