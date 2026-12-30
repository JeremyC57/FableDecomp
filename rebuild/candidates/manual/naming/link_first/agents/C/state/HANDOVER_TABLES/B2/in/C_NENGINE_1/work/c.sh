# c.sh ROW.. : comp.py in the lane's environment; one row: at once, more rows: in a trial place
S0=SCRATCH; X0=$S0/lanes/CB3/ne1; source $S0/lanes/CB3/ht.sh; source $S0/wine/env.sh; export W=$S0/wt_cb3_t FABLE_ROOT=$S0/wt_cb3_t FABLE_REPO=$S0/wt_cb3_t
if [ $# -le 1 ]; then flock -s $S0/lanes/head3.lock nice -n 19 python3 $X0/comp.py "$@"; else flock -s $S0/lanes/head3.lock bash $S0/swarm/trial.sh python3 $X0/comp.py "$@"; fi
