#!/usr/bin/env bash
# link488.sh <batch>: the /FORCE link gate (linkgate488.py, self flips in the watch set) then the planted control (linkctl482.sh), background.
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; W=$S/w22/agentNF490; b=$1
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; cd $W; mkdir -p evidence
timeout 900 python3 tools/linkgate488.py $b $b $(cat work/${b}_tg.txt) > work/lk_$b.out 2>&1
bash tools/linkctl482.sh $b
echo done > work/link_$b.done
