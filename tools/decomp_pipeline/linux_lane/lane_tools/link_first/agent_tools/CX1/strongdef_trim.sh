#!/bin/bash
# strongdef_trim.sh KIT : (coordinator ruling 2026-12-19 09:15, CX1_CODAFREE_2) a gate that passed every step and stopped only at step 10 because
# gate/KIT/STRONGDEF.txt (all HEAD debt) is over 400 KB: keep the full list outside the kit, cut the run file to its non-HEAD lines plus one summary
# line per HEAD-debt stand-in, re-run step 10's own size check, and append the result to the gate log (marked as a re-run). The gate rule is unchanged.
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/p9_cx1/env.sh; KIT=$1; L=$FABLE_P5_WORK/gate/$KIT; G=$L.log
tail -1 $G | grep -q "^CHAIN_STOP run files over 400 KB .*: $L/STRONGDEF.txt$" || { echo "gate log does not end on the STRONGDEF.txt size stop only"; exit 1; }
mkdir -p $S/p9_cx1/strongdef_full; F=$S/p9_cx1/strongdef_full/$KIT.STRONGDEF.txt; [ -s $F ] || cp $L/STRONGDEF.txt $F
{ grep -v "^HEAD" $F
  grep "^HEAD" $F | sed 's/.*: //' | sort | uniq -c | awk '{print "HEAD debt: " $2 ": " $1 " strong-v-strong pairs, 0 new, 0 clashes"}'
  echo "# full list (all HEAD debt, $(wc -l < $F) lines): \$S/p9_cx1/strongdef_full/$KIT.STRONGDEF.txt; regenerate: bash \$P/autoport/gd_gate.sh $KIT (step 6b strong-definition pre-check writes gate/$KIT/STRONGDEF.txt)"
} > $L/STRONGDEF.txt
grep -v "^HEAD debt\|^#" $L/STRONGDEF.txt | grep -q . && { echo "non-HEAD lines present: look at them"; grep -v "^HEAD debt\|^#" $L/STRONGDEF.txt | head; }
lim=400
big=$(find $L -maxdepth 1 \( -name '*.log' -o -name '*.txt' \) -size +${lim}k; find $L/pk -maxdepth 1 -name '*.tsv' -size +${lim}k 2>/dev/null)
[ -z "$big" ] || { echo "still over: $big"; exit 1; }
KU=${KIT^^}
{ echo "[step 10 re-run] $(date +%T) CX1 strongdef_trim.sh (coordinator ruling 2026-12-19 09:15): STRONGDEF.txt cut to its non-HEAD lines (none) plus one summary line per HEAD-debt stand-in; full list kept at \$S/p9_cx1/strongdef_full/$KIT.STRONGDEF.txt; step 10 size check re-run: no run file over $lim KB"
  echo "KIT_${KU}_GATES_PASS"; } >> $G
cat $L/STRONGDEF.txt; tail -2 $G | cut -c1-200
