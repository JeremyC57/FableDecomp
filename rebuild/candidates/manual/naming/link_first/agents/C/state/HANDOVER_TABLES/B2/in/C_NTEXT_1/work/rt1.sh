# rt1.sh OBJDIR ROW : one row's test alone (no trial place: one compile), NOCTL=1 without the error control
S=SCRATCH; L=$S/lanes/CB3; source $S/wine/env.sh >/dev/null 2>&1; cd $L/nx1; flock -s $S/lanes/head3.lock nice -n 19 python3 -B $L/nx1/rt.py C_NTEXT_1 $1 $2
