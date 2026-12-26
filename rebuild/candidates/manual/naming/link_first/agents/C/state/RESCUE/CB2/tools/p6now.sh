# p6now.sh KIT : pre6 of an installed, built kit on the current origin/FullDecomp-C -> since 2026-12-26 on the head of wt_coord (wt_cb2 moved there), with my two locks. Output appended to bk_KIT.out
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh; K=$1; exec 9> $L/W.lock; flock 9; exec 8> $L/heavy.lock; flock 8
cd $W; git checkout -q -- . ; git clean -fdq rebuild tools ghidra_out; git checkout -q --detach $(git -C $S/wt_coord rev-parse HEAD); echo "== pre6 of $K at $(git log -1 --format=%h) $(date +%T)" >> $L/bk_$K.out
[ -s $KITS/$K/logs/kit_tests.log ] || { python3 $LT/link_first/coordinator/kit_tests.py $K > $KITS/$K/logs/kit_tests.log 2>&1; tail -1 $KITS/$K/logs/kit_tests.log >> $L/bk_$K.out; }   # a kit under a new name
exec 6> $L/run_$K.lock; flock 6   # the pre-check and the gate of one kit share the folder run_KIT and never run together (22:32: the pre-check cleared it under the gate of C_IPTR_4)
CB2_ENV=$L/e.sh bash $L/tools/pre6.sh $K $L/w_$K >> $L/bk_$K.out 2>&1
