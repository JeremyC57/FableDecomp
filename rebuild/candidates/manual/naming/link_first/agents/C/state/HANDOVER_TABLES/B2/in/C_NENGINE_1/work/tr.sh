# tr.sh LOG ROW.. : tests of ne1/tests on obj/n with the planted errors
S0=SCRATCH; X0=$S0/lanes/CB3/ne1; source $S0/lanes/CB3/ht.sh; source $S0/wine/env.sh; O=$1; shift
flock -s $S0/lanes/head3.lock nice -n 19 python3 -B $X0/rt2.py C_NENGINE_1 $X0/obj/n "$@" > $O 2>&1
