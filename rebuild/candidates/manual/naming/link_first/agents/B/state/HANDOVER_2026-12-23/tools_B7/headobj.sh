#!/bin/bash
# headobj.sh KDIR : HEAD objects still missing in KDIR/hh
B=LANEROOT/p9_b7; cd $B; source env2; k=$1; for a in $(cat $k/A.txt); do [ -f $k/hh/$a.obj ] || HW=$W/ bash k30x/one.sh $a $B/$k/hh | head -1 | cut -c1-90; done; echo HEADOBJ_DONE
