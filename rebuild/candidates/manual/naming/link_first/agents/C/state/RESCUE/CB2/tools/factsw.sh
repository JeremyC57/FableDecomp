# factsw.sh KIT : waits for PRE6 of the kit, then facts.sh and usedchk.sh in wt_cb2_g at the kit's base
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=$1; until grep -qE "^(PRE6|BK STOP)" $L/bk_$K.out; do sleep 10; done; grep -q "^PRE6 OK" $L/bk_$K.out || exit
b=$(grep "^== $K" $L/bk_$K.out | tail -1 | grep -oE "[0-9a-f]{10}"); exec 7> $L/G.lock; flock 7; git -C $S/wt_cb2_g checkout -q --detach $b; rm -f $L/run_$K/facts.done
CB2_ENV=$L/e_g.sh nice -n 10 bash $L/tools/facts.sh $K > $L/run_$K/facts.txt 2>&1; CB2_ENV=$L/e_g.sh nice -n 10 bash $L/tools/usedchk.sh $K; echo done > $L/run_$K/facts.done
