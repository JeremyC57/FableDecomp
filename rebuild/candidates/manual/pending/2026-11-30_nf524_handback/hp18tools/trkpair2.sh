#!/usr/bin/env bash
# trkpair.sh <tag> <spec.json>: HEAD baseline and the spec's dry run back to back on the live repo (C31W), then trkdiff.
# Writes work/trk/<tag>_head, work/trk/<tag>, work/trk/<tag>.tsv; records the catalog / table mtimes before and after.
W=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF524
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; T=$W/work/trk
st() { stat -c '%n %Y %s' rebuild/build_candidates.ps1 rebuild/oracles/reloc_bindings.tsv rebuild/oracles/self_symbols.tsv rebuild/oracles/auto-re-candidates.tsv rebuild/oracles/descriptive_names.tsv | md5sum; }
a=$(st)
timeout 900 python3 -I -B $W/tools/trk_sandbox.py $T/$1_head > $T/$1_head.log 2>&1
timeout 900 python3 -I -B $W/tools/trk_sandbox.py $T/$1 $2 > $T/$1.log 2>&1
b=$(st)
[ "$a" = "$b" ] && echo "REPO_STABLE $a" > $T/$1.stable || echo "REPO_CHANGED $a / $b" > $T/$1.stable
cd $T; python3 -I -B $W/tools/trkdiff.py $1_head/status/rec.json $1/status/rec.json $2 $1.tsv > $1.diff 2>&1
echo DONE >> $T/$1.stable
