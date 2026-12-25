#!/bin/bash
# merge3.sh NAME C_BASE C_NEW: bring R1's step BASE..NEW onto blt by a three-way merge of each file (NE3_ kit names made C_ on both sides); the text before goes to v12/NAME/orig; prints conflicts
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=$1 A=$2 B=$3; T=$S/r2/R1/tree; Q=$L/v12/$N; mkdir -p $Q/m; cd $L/blt; : > $L/k/C_$N.patch
sb() { sed 's/NE3_\(ATMOS_1\|ATMOS_2\|EVENT_LISTS_1\|BANK_LISTS_1\|BANK_CLASS_1\|SYSTEM_LIST_1\)/C_\1/g'; }
git -C $T diff --name-status --no-renames $A $B -- rebuild/src rebuild/tests rebuild/include | while IFS=$'\t' read st f; do
 echo "diff --git a/$f b/$f" >> $L/k/C_$N.patch; [ -f $f ] && { mkdir -p $Q/orig/$(dirname $f); [ -f $Q/orig/$f ] || cp $f $Q/orig/$f; }
 case $st in A) [ -f $f ] && echo "EXISTS $f"; mkdir -p $(dirname $f); git -C $T show $B:$f | sb > $f;; D) echo "DELETED $f";;
 M) git -C $T show $A:$f | sb > $Q/m/a; git -C $T show $B:$f | sb > $Q/m/b; if cmp -s $Q/m/a $f; then cp $Q/m/b $f; else cp $f $Q/m/o; git merge-file -L blt -L base -L R1 $Q/m/o $Q/m/a $Q/m/b; r=$?; cp $Q/m/o $f; [ $r = 0 ] && echo "merged $f" || echo "CONFLICT $r $f"; fi;; *) echo "? $st $f";; esac; done
