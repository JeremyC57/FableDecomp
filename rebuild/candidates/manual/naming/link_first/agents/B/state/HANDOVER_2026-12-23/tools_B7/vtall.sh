#!/bin/bash
# vtall.sh KDIR.. : vtkit.sh on every row of the kit whose HEAD or new object holds a class table (before a build); output KDIR/vtall.out
B=LANEROOT/p9_b7; cd $B; for k in "$@"; do L=""; for a in $(cat $k/A.txt); do [ "$(llvm-nm $k/no/$a.obj $k/hh/$a.obj 2>/dev/null | grep -cF '??_7')" -gt 0 ] && L="$L $a"; done; [ -z "$L" ] && { echo "$k no tables"; continue; }; nice -n 12 bash tools2/vtkit.sh $B/$k $L > $k/vtall.out 2>&1; echo "== $k $(wc -w <<<"$L") rows: $(grep -c STOP $k/vtall.out) stop lines"; done
