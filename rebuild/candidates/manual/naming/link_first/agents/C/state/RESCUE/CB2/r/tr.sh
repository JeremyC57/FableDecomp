# tr.sh KIT OUT ROW.. : small trial of r/KIT/e/ROW.cpp in wt_cb2_h with r/KIT/inc, result r/KIT/OUT (waits for trial.lock)
. /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh; S=/tmp/claude-0/s/912842151751/scratchpad; K=$1; O=$S/lanes/CB2/r/$K/$2; shift 2; cd $S/wt_cb2_h
TT=wt_cb2_h XF="-IZ:$S/lanes/CB2/r/$K/inc $X2" flock $S/lanes/trial.lock nice -n 19 bash $S/lanes/CB2/tools/try1.sh $K "$@" > $O 2>&1; echo T_DONE >> $O
