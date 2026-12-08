#!/bin/bash
# mkrun.sh <run> <addr>...: run skeleton: rows.txt, orig/<a>.cpp (worktree HEAD source), rows/<a>.cpp (copy to edit), head/payload.json (recheck.py)
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
R=$1; shift; mkdir -p $R/orig $R/rows $R/head $A/work/$(basename $R)/head
: > $R/rows.txt
for a in "$@"; do echo $a >> $R/rows.txt; f=$(ls $W/rebuild/src/compiled/*/*/*_$a.cpp | head -1); cp $f $R/orig/$a.cpp; [ -f $R/rows/$a.cpp ] || cp $f $R/rows/$a.cpp; done
cd $W && python3 $T/recheck.py $A/work/$(basename $R)/head "$@" > /dev/null && cp $A/work/$(basename $R)/head/payload.json $R/head/payload.json
python3 -c "import json;print(len(json.load(open('$R/head/payload.json'))['result']['authored']),'head entries')"
