# startb3.sh: the build of C_ONE_03, after C_ONE_01 and C_NR407_5 (order of main, 30 Dec): waits for the file GO here (names1 writes it when both are through with the build tree) and for the lane. Ends B3DONE.
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB1; K=C_ONE_03; P=$S/swarm/kitwork/$K
until [ -e $P/GO ]; do sleep 5; done
bash $S/lanes/CB2/tools/lowload.sh; until flock -n $L/pm/b3.lock true && ! pgrep -f "t/final.sh" >/dev/null; do sleep 5; done
unset BT; export BASEREF=$(git -C $S/wt_coord rev-parse origin/FullDecomp-C); echo "start $(date +%T) base $BASEREF"; echo $BASEREF > $P/base.txt
bash $P/b3_taken.sh $K > $L/pm/b3_$K.out 2>&1; echo "ended $(date +%T)"; echo "B3DONE $(date +%T)"
