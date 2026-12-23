#!/bin/bash
# cfill.sh : census for the rows of census/addrs.txt without an entry, 15 per use of the shared probe slot
source /opt/fable_lane/p9_b4.env; B=$S/p9_b4; cd $B/w2; export FABLE_ROOT=$PWD
python3 $B/tools/cfill.py; n=$(python3 $B/tools/cf.py | tee /dev/stderr | cut -d" " -f1); head -$n $B/census/addrs.txt > $B/census/x; mv $B/census/x $B/census/addrs.txt   # only rows that name an old symbol of my kits
split -l 15 $B/census/addrs.txt $B/census/part_
for p in $B/census/part_*; do timeout 600 nice -n 10 $S/sr/flock_probe env S=$B python3 tools/decomp_pipeline/linux_lane/lane_tools/link_first/coordinator/census/drv.py 0 1 $p > /dev/null 2>&1; rm -f $p; done
