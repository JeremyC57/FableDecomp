#!/bin/bash
# pk1.sh <obj> <addr> <leaf>: pk_all on one object, non-EQ lines only
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
export FABLE_ROOT=$W; cd $W && env -u TMPDIR -u TMP python3 -I -B $T/pk_all/pk_all.py $1 $2 --leaf="$3" --tsv 2>&1 | awk -F'\t' '$1!~/^EQ/ && $1!="NOADDR"' | cut -c1-200
