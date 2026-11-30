#!/usr/bin/env bash
# job_trk2.sh: tracker rerun at the new HEAD: base2 (tree) and u2 (spec_all2.json), then trkdiff. Sequential; no compile beside it.
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; A=$S/w22/agentNF526; W=$A/work
bash $A/hptools/job_trk.sh base2 -
bash $A/hptools/job_trk.sh u2 $W/spec_all2.json
python3 -I -B $A/hptools/trkdiff.py $W/trk/base2/status/rec.json $W/trk/u2/status/rec.json $W/spec_all2.json $A/evidence/tracker/trkdiff2.tsv > $A/evidence/tracker/trkdiff2.txt 2>&1
echo JOBDONE > $W/trk2.done
