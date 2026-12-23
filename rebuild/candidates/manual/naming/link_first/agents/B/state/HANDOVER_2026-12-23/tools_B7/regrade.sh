#!/bin/bash
# regrade.sh KDIR : recompile every row whose source is newer than its trial object
B=LANEROOT/p9_b7; cd $B; source env2; k=$1; for a in $(cat $k/A.txt); do if [ $k/p/$a.cpp -nt $k/no/$a.obj ]; then cp $k/p/$a.cpp $(ls hw/rebuild/src/compiled/*/*/*_$a.cpp); bash tools2/try_hw.sh $B/$k $a $B/$k/p/$a.cpp | head -1 | cut -c1-70; cp $k/g/$a/$a.obj $k/no/; fi; [ -f $k/hh/$a.obj ] || echo nohh $a; done
