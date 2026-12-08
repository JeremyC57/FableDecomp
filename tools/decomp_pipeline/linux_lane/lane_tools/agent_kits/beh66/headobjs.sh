#!/bin/bash
# headobjs.sh <tag> <addr>...: HEAD sources of landed rows (recheck.py) compiled by vland --recheck-landed (non-strict) into $A/lvw_head_<tag>
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
tag=$1; shift; D=$A/work/head_$tag; rm -rf $D $A/lvw_head_$tag; mkdir -p $D; cd $W
python3 $T/recheck.py $D "$@" > /dev/null
while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
FABLE_ROOT=$W FABLE_HDR_OVERLAY=$A/emptyovl LANDVERIFY_WORK=$A/lvw_head_$tag timeout 1500 python3 -u $T/vland.py $D/payload.json $D/oracle.tsv --recheck-landed > $D/vland.log 2>&1
grep -E '^[0-9a-f]{8} ' $D/vland.log | grep -v WARN | cut -c1-100
