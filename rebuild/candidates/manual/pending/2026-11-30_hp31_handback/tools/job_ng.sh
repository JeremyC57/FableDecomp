#!/usr/bin/env bash
# job_ng.sh: name_gate HEAD (no overlay) v new (overlay) for every HP31 row; sequential, timeout 900 each.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP31
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; E=$A/evidence/final/ng; mkdir -p $E
NG=tools/decomp_pipeline/linux_lane/lane_tools/name_gate.py
while read a hs; do
  nl=$(grep -m1 '^// Leaf:' $A/rows/i1/$a.cpp | awk '{print $3}'); hl=$(awk -F'\t' -v a=$a '$1==a{print $2}' rebuild/oracles/self_symbols.tsv | tail -1)
  (unset FABLE_HDR_OVERLAY; timeout 900 python3 -I -B $NG $a $hs "$hl" > $E/ng_h_$a.txt 2>&1)
  (export FABLE_HDR_OVERLAY=$A/HEADERS/rebuild/include; timeout 900 python3 -I -B $NG $a $A/rows/i1/$a.cpp "$nl" > $E/ng_n_$a.txt 2>&1)
  echo "$a HEAD: $(tail -1 $E/ng_h_$a.txt) | new: $(tail -1 $E/ng_n_$a.txt)" >> $E/SUMMARY.txt
done < $A/work/f.sources
echo JOBDONE > $A/work/ng.done
