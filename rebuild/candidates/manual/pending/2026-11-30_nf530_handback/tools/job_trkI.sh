#!/usr/bin/env bash
# job_trkI.sh: tracker dry runs u_I1 and u_I3 (spec_I1 / spec_I3) on the same tree as base1, then trkdiff v base1. Sequential; no compile beside it.
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; A=$S/w22/agentNF530; W=$A/work
for b in I1 I3; do bash $A/hptools/job_trk.sh u_$b $W/spec_$b.json; mkdir -p $A/batches/$b/evidence/tracker
  python3 -I -B $A/hptools/trkdiff.py $W/trk/base1/status/rec.json $W/trk/u_$b/status/rec.json $W/spec_$b.json $A/batches/$b/evidence/tracker/trkdiff.tsv > $A/batches/$b/evidence/tracker/trkdiff.txt 2>&1; done
echo JOBDONE > $W/trkI.done
