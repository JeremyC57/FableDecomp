#!/usr/bin/env bash
# job_strict.sh <tag> <listfile>: HEAD rows, recheck payload + repo vland.py STRICT (LANDVERIFY_STRICT_HEADERS=1) into work/st_<tag>; no locks.
export S=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; A=$S/w22/agentHP37; cd /home/user/FableDecomp
W=$A/work/st_$1; mkdir -p $W/pay
timeout 900 python3 -I -B tools/decomp_pipeline/linux_lane/lane_tools/recheck.py $W/pay $(cat $2) > $W/recheck.log 2>&1
LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_WORK=$W/wd timeout 900 python3 -u tools/decomp_pipeline/linux_lane/lane_tools/vland.py $W/pay/payload.json $W/pay/oracle.tsv --recheck-landed > $W/vland.log 2>&1
echo "rc=$?" >> $W/vland.log; echo JOBDONE > $W/done
