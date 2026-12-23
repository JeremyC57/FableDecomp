#!/bin/bash
# vtnew.sh KIT:ADDR.. : the approved check (vtgate2 + vtbetter of sr/vtfix) on the HEAD object v the prepared one
B=LANEROOT/p9_b7; source $B/env2; cd $W; V=$S/sr/vtfix; export VTG_HEAD_BINDINGS=$B/vtq/n/bind_head.tsv; O=$B/vtq/n
for q in "$@"; do k=${q%%:*}; a=${q##*:}
  python3 -B $V/vtgate2.py $B/$k/hh/$a.obj > $O/h_$a.txt 2>&1; python3 -B $V/vtgate2.py $B/$k/no/$a.obj > $O/n_$a.txt 2>&1
  g=$B/$k/VT_GONE.tsv; if [ "$(tail -1 $O/n_$a.txt)" = "GATE2 OK" ]; then echo "== $q OK"; elif cmp -s <(sed 's/A0x[0-9a-f]\{8\}/A0x/g' $O/h_$a.txt) <(sed 's/A0x[0-9a-f]\{8\}/A0x/g' $O/n_$a.txt); then echo "== $q HEAD"; else r=$(python3 -B $V/vtbetter.py $a $O/h_$a.txt $O/n_$a.txt $g $O/em 2>&1); rc=$?; echo "== $q $([ $rc = 0 ] && echo PASS || echo STOP)"; echo "$r"; fi
done
