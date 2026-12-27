# trn.sh KIT OUT ROW.. : trial for the kit in work (no trial.lock: not a later kit)
. /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh; S=/tmp/claude-0/s/912842151751/scratchpad; K=$1; O=$S/lanes/CB2/r/$K/$2; shift 2; cd $S/wt_cb2_h
TT=wt_cb2_h XF="-IZ:$S/lanes/CB2/r/$K/inc $X2" nice -n 10 bash $S/lanes/CB2/tools/try1.sh $K "$@" > $O 2>&1; echo T_DONE >> $O; n=$(grep -c . $S/lanes/CB2/r/$K/in.txt); [ $# -ge $n ] && cp $O $S/lanes/CB2/r/$K/try.out   # 2026-12-27: selch.py and sd7.sh read try.out; a trial of all rows is one
