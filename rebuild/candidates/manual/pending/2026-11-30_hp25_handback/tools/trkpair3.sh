#!/usr/bin/env bash
# trkpair3.sh <tag> <spec.json> <head_tag>: HP25: the spec's dry run with trk_sandbox25.py (table_add_file) against an existing HEAD baseline
# work/trk/<head_tag>_head (same repo state: the catalog / table checksum is compared with <head_tag>.stable), then trkdiff.
W=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP25
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; T=$W/work/trk
st() { stat -c '%n %Y %s' rebuild/build_candidates.ps1 rebuild/oracles/reloc_bindings.tsv rebuild/oracles/self_symbols.tsv rebuild/oracles/auto-re-candidates.tsv rebuild/oracles/descriptive_names.tsv | md5sum; }
a=$(st)
timeout 900 python3 -I -B $W/tools/trk_sandbox25.py $T/$1 $2 > $T/$1.log 2>&1
b=$(st)
[ "$a" = "$b" ] && echo "REPO_STABLE $a" > $T/$1.stable || echo "REPO_CHANGED $a / $b" > $T/$1.stable
grep -q "$(echo $a | cut -d' ' -f1)" $T/$3.stable && echo "BASE_SAME_AS $3" >> $T/$1.stable || echo "BASE_DIFFERS_FROM $3" >> $T/$1.stable
cd $T; python3 -I -B $W/tools/trkdiff.py $3_head/status/rec.json $1/status/rec.json $2 $1.tsv > $1.diff 2>&1
echo DONE >> $T/$1.stable
