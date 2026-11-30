#!/usr/bin/env bash
# job_trk.sh <tag> <spec|-> : tracker dry run in a shadow repo (trk_sandbox25.py; HEAD baseline when spec is "-"), with a repo-stability stamp.
W=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP27
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; T=$W/work/trk; mkdir -p $T
st() { stat -c '%n %Y %s' rebuild/build_candidates.ps1 rebuild/oracles/reloc_bindings.tsv rebuild/oracles/self_symbols.tsv rebuild/oracles/auto-re-candidates.tsv rebuild/oracles/descriptive_names.tsv | md5sum; }
a=$(st)
if [ "$2" = "-" ]; then timeout 900 python3 -I -B $W/tools/trk_sandbox25.py $T/$1 > $T/$1.log 2>&1; else timeout 900 python3 -I -B $W/tools/trk_sandbox25.py $T/$1 $2 > $T/$1.log 2>&1; fi
b=$(st); [ "$a" = "$b" ] && echo "REPO_STABLE $a" > $T/$1.stable || echo "REPO_CHANGED $a / $b" > $T/$1.stable
echo DONE >> $T/$1.stable
