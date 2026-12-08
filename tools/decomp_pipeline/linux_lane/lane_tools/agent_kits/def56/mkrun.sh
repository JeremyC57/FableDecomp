#!/bin/bash
while [ -e /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/LANDING_IN_PROGRESS ]; do sleep 60; done
# mkrun.sh <run> <addr...>: run dir skeleton: rows.txt, head/payload.json (recheck.py, filtered to the rows), orig/ (HEAD source + test)
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad
A=$S/w23/agentDEF56; W=$S/w23/wt_DEF56; T=$W/tools/decomp_pipeline/linux_lane/lane_tools
r=$1; shift; R=$A/runs/$r; K=$A/runwork/${r}_work
mkdir -p $R/rows $R/orig $R/head $R/evidence $K/head
printf "%s\n" "$@" > $R/rows.txt
cd $W && python3 $T/recheck.py $K/head "$@" > $K/head/recheck.log 2>&1
python3 - $K/head/payload.json $R/head/payload.json "$@" <<'P'
import json,sys
d=json.load(open(sys.argv[1])); want=set(sys.argv[3:])
d["result"]["authored"]=[e for e in d["result"]["authored"] if e["address"] in want]
json.dump(d,open(sys.argv[2],"w"),indent=1)
print([(e["address"],e["leaf"],repr(e.get("pass_pattern"))) for e in d["result"]["authored"]])
P
for a in "$@"; do cp $(find $W/rebuild/src/compiled -name "*_$a.cpp") $R/orig/$a.cpp; t=$(find $W/rebuild/tests -name "*_${a}_test.cpp"); [ -n "$t" ] && cp $t $R/orig/${a}_test.cpp; done
ls $R/orig
