#!/usr/bin/env bash
# job_ng.sh <unitdir> <outdir> [overlay|-]: repo name_gate.py, HEAD (orig/, HEAD self from the tracker base) and new (rows/, its // Leaf:)
# per row, each under timeout 900; S=work/fakeS for name_gate only (its compile dir $S/wine/ng stays in this folder).
export S=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset FABLE_HDR_OVERLAY TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; A=$S/w22/agentHP37; cd /home/user/FableDecomp
U=$1; O=$2; OV=${3:--}; mkdir -p $O $A/work/fakeS/wine; B=${TRKBASE:-$S/lhp36/post_trk/trk/after.json}
for a in $(cat $U/rows.txt); do
  hl=$(python3 -c "import json;print(json.load(open('$B'))['$a']['self_leaf'])"); nl=$(grep -m1 '^// Leaf:' $U/rows/$a.cpp | awk '{print $3}')
  S=$A/work/fakeS timeout 900 python3 -I -B tools/decomp_pipeline/linux_lane/lane_tools/name_gate.py $a $U/orig/$a.cpp "$hl" > $O/ng_h_$a.txt 2>&1
  ( [ "$OV" != "-" ] && export FABLE_HDR_OVERLAY=$OV; S=$A/work/fakeS timeout 900 python3 -I -B tools/decomp_pipeline/linux_lane/lane_tools/name_gate.py $a $U/rows/$a.cpp "$nl" > $O/ng_n_$a.txt 2>&1 )
  echo "$a HEAD: $(tail -1 $O/ng_h_$a.txt) | NEW: $(tail -1 $O/ng_n_$a.txt)" >> $O/SUMMARY.txt
done
echo JOBDONE >> $O/SUMMARY.txt
