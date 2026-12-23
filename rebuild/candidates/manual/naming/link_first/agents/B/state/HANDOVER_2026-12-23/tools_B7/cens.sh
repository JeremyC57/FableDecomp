#!/bin/bash
# cens.sh KDIR : fill my private census cache (hard-linked copy of the shared one, refreshed first) for the landed rows the builder's text census would hit. Run on a clean $W.
source LANEROOT/p9_b7/env2; K=$1; B=$S/p9_b7; cd $W; [ -z "$(git status --porcelain -- rebuild)" ] || { echo "tree not clean"; exit 3; }
cp -aln $S/census/cache/. $B/census/cache/ 2>/dev/null; [ -e $K/src ] || ln -s p $K/src
export FABLE_CENSUS_CACHE=$B/census/cache CENSUS_CACHE=$B/census/cache
A=$(python3 $B/tools2/censmiss.py $K | tail -1); echo "missing: ${A:-none}"; [ -n "$A" ] || exit 0
printf '%s\n' $A > $B/census/addrs.txt
S=$B CENSUS_TAG=b7 nice -n 10 python3 $LT/link_first/coordinator/census/drv.py 0 1 $B/census/addrs.txt 2>&1 | tail -2
