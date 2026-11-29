#!/usr/bin/env bash
# lockpre491.sh <batch>: claim each batch row's lock (owner NF491) FIRST, then clang-precheck (pre481.sh) its HEAD source (orig/rows) and its
# new source (rows/), in that order, into work/pre_<b>.log. A row whose lock is not OK is reported LOCK_REFUSED and not prechecked.
: ${S:?}; W=$S/w22/agentNF510; b=$1; B=$W/batches/$b; cd $W
LOCK=/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/lock.sh
: > work/pre_$b.log
for a in $(cat $B/rows.txt); do
  r=$(bash $LOCK NF510 $a); case "$r" in OK*) ;; *) echo "LOCK_REFUSED $a $r" >> work/pre_$b.log; continue;; esac
  bash tools/pre481.sh work/pre_$b.log $B/orig/rows/$a.cpp $B/rows/$a.cpp
done
grep -v PRE_DONE work/pre_$b.log | awk '{print $1}' | sort | uniq -c
