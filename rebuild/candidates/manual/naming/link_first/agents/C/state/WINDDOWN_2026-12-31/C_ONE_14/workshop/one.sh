# one.sh ROWS|@FILE : chk of rows of the stage (own helper)
S=${SCRATCH:?}; cd $S/lanes/CB2/names14; . ./env1.sh; cd ${SCRATCH:?}/lanes/CB2/names14; NAMES1_JOBS=2 NAMES1_T=t_14 nice -n 19 python3 -B chk.py w/C_ONE_14 "$@" 2>&1
