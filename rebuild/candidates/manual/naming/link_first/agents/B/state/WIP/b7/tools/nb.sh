#!/bin/bash
# nb.sh SPELLING [n] : names around SPELLING in address order (Ego_r and FableWin)
source /opt/fable_lane/p9_b7.env; cd $W/ghidra_out; n=${2:-6}
for f in egor_pdb_names fablewin_pdb_names; do [ -f $S/p9_b7/$f.sorted ] || sort -k1,1 $f.tsv > $S/p9_b7/$f.sorted; echo "== $f"; grep -F -m1 -B$n -A$n -- "$1" $S/p9_b7/$f.sorted | cut -c1-200; done
