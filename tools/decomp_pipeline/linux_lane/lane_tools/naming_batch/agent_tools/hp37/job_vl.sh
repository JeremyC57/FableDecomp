#!/usr/bin/env bash
# job_vl.sh <paydir> <tag> [overlay|-]: repo vland.py --recheck-landed on <paydir>/head and <paydir>/new, non-strict then strict
# (LANDVERIFY_STRICT_HEADERS=1), each under timeout 900, LANDVERIFY_WORK in work/vl_<tag>_<side>_<mode>; overlay on the new side only.
export S=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; A=$S/w22/agentHP37; cd /home/user/FableDecomp
P=$1; T=$2; OV=${3:--}; V=tools/decomp_pipeline/linux_lane/lane_tools/vland.py
for mode in ns st; do for side in head new; do
  W=$A/work/vl_${T}_${side}_${mode}; mkdir -p $W
  ( [ $mode = st ] && export LANDVERIFY_STRICT_HEADERS=1; [ $side = new ] && [ "$OV" != "-" ] && export FABLE_HDR_OVERLAY=$OV
    LANDVERIFY_WORK=$W/wd timeout 900 python3 -u $V $P/$side/payload.json $P/$side/oracle.tsv --recheck-landed > $W/vland.log 2>&1; echo "rc=$?" >> $W/vland.log )
  [ ${SKIPST:-0} = 1 ] && [ $mode = ns ] && continue
done; [ ${SKIPST:-0} = 1 ] && break; done
echo JOBDONE > $A/work/vl_$T.done
