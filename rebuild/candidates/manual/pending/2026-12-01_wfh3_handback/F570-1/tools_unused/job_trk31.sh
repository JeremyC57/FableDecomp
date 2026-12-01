#!/usr/bin/env bash
[ -e /tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/LANDING_IN_PROGRESS ] && { echo 'LANDING_IN_PROGRESS: refused'; exit 3; }
A=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/wfh3/F570-1
export S=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad; source $S/wine/env.sh >/dev/null 2>&1; cd /home/user/FableDecomp
cat .git/refs/heads/FullDecomp > $A/work/trk31.head
bash $A/tools/job_trk.sh base31 -
bash $A/tools/job_trk.sh u31 $A/work/spec_p1.json
timeout 900 python3 -I -B $A/tools/trkdiff.py $A/work/trk/base31/status/rec.json $A/work/trk/u31/status/rec.json $A/work/spec_p1.json $A/evidence/i1/trkdiff.tsv > $A/evidence/i1/trkdiff.txt 2>&1
echo JOBDONE > $A/work/trk31.done
