#!/usr/bin/env bash
# job_ng.sh <b>: name_gate HEAD (landed source + base2 rec self_leaf) v new (rows/ + Leaf) for every row, sequential, timeout 900 each.
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; A=$S/w22/agentNF530; W=$A/work; R=rebuild/src/compiled
b=$1; B=$A/batches/$b; E=$B/evidence/name_gate; mkdir -p $E
for a in $(cat $B/rows.txt); do g=$(grep -m1 -oP '^//\s*Leaf:\s*\K\S+' $B/rows/$a.cpp); hg=$(python3 -c "import json;print(json.load(open('$W/trk/base1/status/rec.json'))['$a'].get('self_leaf',''))")
  timeout 900 python3 -B tools/decomp_pipeline/linux_lane/lane_tools/name_gate.py $a $(ls $R/*/*/*_$a.cpp | head -1) "$hg" > $E/head_$a.txt 2>&1
  timeout 900 python3 -B tools/decomp_pipeline/linux_lane/lane_tools/name_gate.py $a $B/rows/$a.cpp "$g" > $E/new_$a.txt 2>&1
  echo "$a HEAD: $(tail -1 $E/head_$a.txt) NEW: $(tail -1 $E/new_$a.txt)" >> $E/SUMMARY.txt; done
echo JOBDONE > $W/ng_$b.done
