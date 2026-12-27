L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4; cd $L/../../wt_cb4_t; for r in $(cat $2); do nice -n 15 bash $L/tools/q.sh $1 $r > $L/r/qd_$r.out 2>&1; done; echo QDDONE
