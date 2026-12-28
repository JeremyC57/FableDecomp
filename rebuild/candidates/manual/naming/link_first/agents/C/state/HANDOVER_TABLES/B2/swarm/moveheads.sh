#!/bin/bash
# moveheads.sh FULLSHA [3|4|c ...]: main only. Brings census tree, lane 3 (PIN, wt_cb3, wt_cb3_t) and lane 4 (tree, HEAD4) to a head; waits for the lane's ticket and for every reader
S=SCRATCH; H=$(git -C /home/user/FableDecomp rev-parse --verify "$1^{commit}") || exit 1; [ ${#1} = 40 ] || { echo "full sha"; exit 1; }; shift; [ $# = 0 ] && set -- c 3 4
for x in "$@"; do case $x in
c) exec 5>$S/lanes/census.lock; flock 5; git -C $S/wt_census checkout -q --detach $H || { echo "STOP wt_census"; exit 1; }; bash $S/census/fill.sh 2; flock -u 5; echo "census tree at ${H:0:10}, fill started";;
3|4) t=$S/swarm/tickets/lane$x; until mkdir $t 2>/dev/null; do sleep 20; done; echo MAIN > $t/KIT
 exec 6>$S/lanes/head$x.lock; flock 6; exec 7>$S/lanes/trial.lock; flock 7; ok=1
 if [ $x = 3 ]; then for w in wt_cb3 wt_cb3_t; do [ -z "$(git -C $S/$w status --porcelain -- rebuild tools ghidra_out | head -1)" ] || { echo "STOP $w not clean"; ok=0; }; done
  [ $ok = 1 ] && for w in wt_cb3 wt_cb3_t; do git -C $S/$w checkout -q --detach $H || ok=0; done; [ $ok = 1 ] && echo $H > $S/lanes/CB3/sh2/PIN
 else BASEREF=$H bash $S/lanes/CD2/tools/htup.sh | tail -1; [ "$(cat $S/lanes/CD2/tree/BASE)" = $H ] && echo $H > $S/lanes/HEAD4 || ok=0; fi
 flock -u 7; flock -u 6; rm $t/KIT; rmdir $t; echo "lane $x: $([ $ok = 1 ] && echo at ${H:0:10} || echo STOP)";;
esac; done
