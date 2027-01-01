#!/bin/bash
# sw.sh OUT DIR.. : flag sweep of one-row trial folders; prints runs of the same result
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; K=$S/keep/ED6; O=$1; shift; : > $O
for d in "$@"; do a=$(cat w/$d/rows); for f in $FL; do grep -v "^$a" $S/lanes/ED2/snapflags.tsv > w/$d/fl.tsv; printf '%s\t/O2 /Oy /W3 %s\n' $a $f >> w/$d/fl.tsv
 NAMES1_FLAGS=$PWD/w/$d/fl.tsv bash $K/L1/tc.sh w/$d > /dev/null; echo "$d $f $(python3 $K/UI/ownfull.py w/$d -v | awk '{if($2=="strong")s=s" own:"$4 $6 ($6=="DIFFERS"?$5:"") ($7=="TARGETS"?"T":""); else if($6!="EQUAL"||$7!="targets")s=s" "$5":"$4} END{print s}')" >> $O; done; done
