#!/usr/bin/env bash
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP31
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1; cd /home/user/FableDecomp
cat .git/refs/heads/FullDecomp > $A/work/trk31b.head
bash $A/tools/job_trk.sh u31b $A/work/spec_p2.json
timeout 900 python3 -I -B $A/tools/trkdiff.py $A/work/trk/base31/status/rec.json $A/work/trk/u31b/status/rec.json $A/work/spec_p2.json $A/evidence/i1/trkdiff_all.tsv > $A/evidence/i1/trkdiff_all.txt 2>&1
echo JOBDONE > $A/work/trk31b.done
