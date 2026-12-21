#!/bin/bash
# gate_a2.sh CUTOFF_EPOCH : AUTO1 pilot runner (scratch, never shipped). Waits for census refresh 40 FINAL_OK (stops at CUTOFF), re-joins
# every pool on the r40 tracker (rejoin.sh), then gates AUTO1_TINST_P2 and AUTO1_TINST_P1 with the unmodified shared land_check.sh
# (gd_gate.sh under the gate slot, wt_gen4). On a stop: the kit rows the log names are dropped (gate_drops.py), the kit is rebuilt
# (chain_a1.sh) and re-gated, at most 3 gates a kit. Summary: $S/auto1/work/gate_summary.txt.
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; A=$S/auto1; SUM=$A/work/gate_summary.txt; CUT=$1
until grep -q FINAL_OK $S/census/final_refresh40.log 2>/dev/null; do
  [ $(date +%s) -gt $CUT ] && { echo "CUTOFF $(date -u +%T): no FINAL_OK; no gated pilot" >> $SUM; exit 2; }; sleep 120; done
echo "FINAL_OK seen $(date -u +%T): $(grep FINAL_OK $S/census/final_refresh40.log | tail -1)" >> $SUM
bash $A/tools/rejoin.sh $S/census/out/trk/real/NAMES.tsv r40 >> $SUM 2>&1
source $A/pilot.env
gate() {  # KIT RES ONLY
  KIT=$1; RES=$2; ONLY=$3; KD=$A/kits_in/$KIT; n0=$(tail -n +1 $FABLE_KITS_OUT/$KIT/SELF_SYMBOLS.tsv | grep -c .)
  echo "$KIT first built rows: $n0" >> $SUM
  for g in 1 2 3; do
    fr=$(df --output=avail -BM / | tail -1 | tr -dc 0-9); [ $fr -lt 4400 ] && { echo "$KIT DISK_STOP ${fr}M free" >> $SUM; return; }
    python3 $S/p9_lf15/tools/finish_lf15.py $KIT $KD > /dev/null || { echo "$KIT FINISH_FAILED" >> $SUM; return; }
    t0=$(date +%s); nice -n 10 bash $FABLE_GATE_SLOT bash $P/autoport/gd_gate.sh $KIT > $A/work/gate_$KIT.$g.out 2>&1; t1=$(date +%s)
    L=$FABLE_P5_WORK/gate/$KIT.log; cp $L $A/work/gate_$KIT.$g.log 2>/dev/null
    n=$(grep -c . $FABLE_KITS_OUT/$KIT/SELF_SYMBOLS.tsv); st=$(grep "steps (s)" $L | tail -1 | grep -o "total=[0-9]*")
    if grep -q "KIT_${KIT}_GATES_PASS" $L; then echo "$KIT gate $g PASS rows=$n $((t1-t0))s $st" >> $SUM; return; fi
    if grep -q HEAD_MOVED $A/work/gate_$KIT.$g.out; then echo "$KIT gate $g HEAD_MOVED: rebuild" >> $SUM
    else
      python3 $A/tools/gate_drops.py $L $FABLE_KITS_OUT/$KIT/SELF_SYMBOLS.tsv > $A/work/gate_$KIT.$g.drops
      echo "$KIT gate $g STOP rows=$n $((t1-t0))s: $(grep -m1 CHAIN_STOP $L | cut -c1-200); drops $(cut -f1 $A/work/gate_$KIT.$g.drops | paste -sd,)" >> $SUM
      [ -s $A/work/gate_$KIT.$g.drops ] || { echo "$KIT stop not row-attributable: kit stops here" >> $SUM; return; }
      cut -f1 $A/work/gate_$KIT.$g.drops >> $A/work/${KIT}_drop.txt
    fi
    bash $A/tools/chain_a1.sh $KIT $RES $ONLY >> $A/work/gate_$KIT.rebuild.log 2>&1
    grep -q CHAIN_BUILT $A/work/gate_$KIT.rebuild.log || { echo "$KIT rebuild did not converge" >> $SUM; return; }
  done
  echo "$KIT no pass after 3 gates" >> $SUM
}
gate AUTO1_TINST_P2 $A/work/pid3c.jsonl $A/work/pilot2_only.txt
gate AUTO1_TINST_P1 $A/work/pid3.jsonl $A/work/pilot1_only.txt
git -C $FABLE_ROOT checkout -q -- . ; git -C $FABLE_ROOT clean -fdq -- rebuild/candidates/manual/pending
echo "GATE_A2_DONE $(date -u +%T) wt_gen4 $(git -C $FABLE_ROOT rev-parse --short=10 HEAD) status lines (incl. untracked): $(git -C $FABLE_ROOT status --porcelain --untracked-files=all | wc -l)" >> $SUM
