#!/bin/bash
# gate_a1.sh KIT... : AUTO1 pilot gate (scratch, never shipped). Waits for census refresh 40 FINAL_OK, then per kit: finish_lf15.py (README),
# gd_gate.sh under the gate slot in wt_gen4 (the shared land_check.sh, all steps incl. 6b and the step-8 tracker-move simulation); on
# HEAD_MOVED one rebuild (build_a1.sh) and one re-gate. Logs: $S/auto1/p5/gate/<KIT>.log; summary lines in $S/auto1/work/gate_summary.txt.
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad
until grep -q FINAL_OK $S/census/final_refresh40.log 2>/dev/null; do sleep 120; done
echo "FINAL_OK seen $(date -u +%T): $(tail -1 $S/census/final_refresh40.log)" >> $S/auto1/work/gate_summary.txt
source $S/auto1/pilot.env
for KIT in "$@"; do
  KD=$S/auto1/kits_in/$KIT
  for try in 1 2; do
    python3 $S/p9_lf15/tools/finish_lf15.py $KIT $KD > /dev/null || { echo "$KIT FINISH_FAILED" >> $S/auto1/work/gate_summary.txt; break; }
    t0=$(date +%s)
    nice -n 10 bash $FABLE_GATE_SLOT bash $P/autoport/gd_gate.sh $KIT > $S/auto1/work/gate_$KIT.$try.out 2>&1
    t1=$(date +%s); L=$FABLE_P5_WORK/gate/$KIT.log
    if grep -q "HEAD_MOVED" $S/auto1/work/gate_$KIT.$try.out && [ $try = 1 ]; then bash $S/auto1/tools/build_a1.sh $KIT >> $S/auto1/work/gate_$KIT.rebuild.log 2>&1; continue; fi
    r=$(grep -o "KIT_${KIT}_GATES_PASS" $L | head -1); st=$(grep "steps (s)" $L | tail -1)
    echo "$KIT try $try $(date -u +%T) $((t1-t0))s ${r:-NO_PASS} | $(grep -E '^STOP|stop |CHAIN_STOP|^FAIL' $L | head -2 | tr '\n' ' ' | cut -c1-300) | $st" >> $S/auto1/work/gate_summary.txt
    cp $L $S/auto1/work/gate_$KIT.log 2>/dev/null
    break
  done
  git -C $FABLE_ROOT checkout -q -- . ; git -C $FABLE_ROOT clean -fdq -- rebuild/candidates/manual/pending
done
echo "GATE_A1_DONE $(date -u +%T) wt_gen4 status lines: $(git -C $FABLE_ROOT status --porcelain | wc -l)" >> $S/auto1/work/gate_summary.txt
