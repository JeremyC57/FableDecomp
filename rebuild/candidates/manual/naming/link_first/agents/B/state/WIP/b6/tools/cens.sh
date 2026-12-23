#!/bin/bash
# cens.sh ADDR... : residual-binder census (repo tool drv.py) of landed rows that have no entry yet, into my own cache (hard-linked copy of the shared one; the shared cache is not written)
source /opt/fable_lane/p9_b6/env2; cd $W; B=/opt/fable_lane/p9_b6; printf '%s\n' "$@" > $B/census/addrs.txt
S=$B CENSUS_TAG=b6 nice -n 10 python3 $LT/link_first/coordinator/census/drv.py 0 1 $B/census/addrs.txt 2>&1 | tail -3
for a in "$@"; do ls -t $B/census/cache/$a.* | head -1 | xargs head -4 | cut -c1-150; done
