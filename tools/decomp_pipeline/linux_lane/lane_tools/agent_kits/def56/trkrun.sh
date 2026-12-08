#!/bin/bash
# trkrun.sh <label> <run>...: tracker moves of the given runs applied in order (sources at their landed paths + mkafter tables) v the worktree
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; A=$S/w23/agentDEF56; W=$S/w23/wt_DEF56
L=$1; shift; export PATH=$A/shim:$PATH; O=$A/x/trk_$L; rm -rf $O; mkdir -p $O
[ -f $A/x/trk_before/rec.json ] || python3 $A/gen/trk.py $A/x/trk_before >/dev/null 2>&1
reps=$(python3 $A/gen/mkafter.py $O/tab $(for r in "$@"; do echo $A/runs/$r; done) | tail -1)
for r in "$@"; do [ -d $A/runs/$r/HEADERS ] && for h in $(cd $A/runs/$r/HEADERS && find . -type f | sed "s|^./||"); do reps="$reps rebuild/include/$h=$A/runs/$r/HEADERS/$h"; done; done
for r in "$@"; do for f in $A/runs/$r/rows/*.cpp; do a=$(basename $f .cpp); p=$(cd $W && ls rebuild/src/compiled/*/*/*_$a.cpp); reps="$reps $p=$f"; done; done
for r in "$@"; do [ -f $A/x/${r}_descriptive_names_after.tsv ] && reps="$reps rebuild/oracles/descriptive_names.tsv=$A/x/${r}_descriptive_names_after.tsv"; done
python3 $A/gen/trk.py $O/after $reps >/dev/null 2>&1
python3 $A/gen/moves.py $A/x/trk_before/rec.json $O/after/rec.json
