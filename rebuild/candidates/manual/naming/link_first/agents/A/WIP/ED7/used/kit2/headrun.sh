#!/bin/bash
# headrun.sh ROW.. : the new tests against the objects of the head (each has to fail)
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/e.sh
K=$L/kit_C_USED_2; H=$K/hd; rm -rf $K/hd; mkdir -p $H/on; cp -r $K/st/rebuild $H/; for a in "$@"; do cp $L/w/used/obj/$a.obj $H/on/; done; python3 $K/mktests.py --head "$@" | grep "open names: \[.\+\]\|??"; python3 $KEEP/tt7.py $H "$@" > $H/log 2>&1; cut -c1-200 $H/tests.tsv
cut -c1-200 $H/tests.tsv; grep -v "^  TEST\|^0\|^  *FAIL" $H/log | cut -c1-300 | head -${N:-12}
