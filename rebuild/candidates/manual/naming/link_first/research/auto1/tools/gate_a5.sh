#!/bin/bash
# gate_a5.sh (gate_a4.sh with chain_a4.sh rebuilds) KIT RES ONLY (AUTO1 run 2: gate_a3.sh with time-tagged log names so a rerun never overwrites a log, and an empty-kit guard): AUTO1 pilot runner (scratch, never shipped). Waits for census refresh 40 FINAL_OK (stops at CUTOFF), re-joins
# every pool on the r40 tracker (rejoin.sh), then gates AUTO1_TINST_P2 and AUTO1_TINST_P1 with the unmodified shared land_check.sh
# (gd_gate.sh under the gate slot, wt_gen4). On a stop: the kit rows the log names are dropped (gate_drops.py), the kit is rebuilt
# (chain_a1.sh) and re-gated, at most 3 gates a kit. Summary: $S/auto1/work/gate_summary.txt.
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; A=$S/auto1; SUM=$A/work/gate_summary.txt; 
source $A/pilot.env
TAG=$(date -u +%H%M)_
gate() {  # KIT RES ONLY
  KIT=$1; RES=$2; ONLY=$3; KD=$A/kits_in/$KIT; n0=$(tail -n +1 $FABLE_KITS_OUT/$KIT/SELF_SYMBOLS.tsv | grep -c .)
  echo "$KIT first built rows: $n0" >> $SUM
  for g in 1 2 3 4; do
    fr=$(df --output=avail -BM / | tail -1 | tr -dc 0-9); [ $fr -lt 4400 ] && { echo "$KIT DISK_STOP ${fr}M free" >> $SUM; return; }
    [ "$(grep -c . $FABLE_KITS_OUT/$KIT/SELF_SYMBOLS.tsv 2>/dev/null)" -gt 0 ] || { echo "$KIT EMPTY_KIT (no rows built)" >> $SUM; return; }
    python3 $S/p9_lf15/tools/finish_lf15.py $KIT $KD > /dev/null || { echo "$KIT FINISH_FAILED" >> $SUM; return; }
    t0=$(date +%s); nice -n 10 bash $FABLE_GATE_SLOT bash $P/autoport/gd_gate.sh $KIT > $A/work/gate_$KIT.$TAG$g.out 2>&1; t1=$(date +%s)
    L=$FABLE_P5_WORK/gate/$KIT.log; cp $L $A/work/gate_$KIT.$TAG$g.log 2>/dev/null
    n=$(grep -c . $FABLE_KITS_OUT/$KIT/SELF_SYMBOLS.tsv); st=$(grep "steps (s)" $L | tail -1 | grep -o "total=[0-9]*")
    if grep -q "KIT_${KIT}_GATES_PASS" $L; then echo "$KIT gate $g PASS rows=$n $((t1-t0))s $st" >> $SUM; return; fi
    if grep -q HEAD_MOVED $A/work/gate_$KIT.$TAG$g.out; then echo "$KIT gate $g HEAD_MOVED: rebuild" >> $SUM
    else
      python3 $A/tools/gate_drops.py $L $FABLE_KITS_OUT/$KIT/SELF_SYMBOLS.tsv > $A/work/gate_$KIT.$TAG$g.drops
      echo "$KIT gate $g STOP rows=$n $((t1-t0))s: $(grep -m1 CHAIN_STOP $L | cut -c1-200); drops $(cut -f1 $A/work/gate_$KIT.$TAG$g.drops | paste -sd,)" >> $SUM
      [ -s $A/work/gate_$KIT.$TAG$g.drops ] || { echo "$KIT stop not row-attributable: kit stops here" >> $SUM; return; }
      cut -f1 $A/work/gate_$KIT.$TAG$g.drops >> $A/work/${KIT}_drop.txt
    fi
    bash $A/tools/chain_a4.sh $KIT $RES $ONLY >> $A/work/gate_$KIT.rebuild.log 2>&1
    grep -q CHAIN_BUILT $A/work/gate_$KIT.rebuild.log || { echo "$KIT rebuild did not converge" >> $SUM; return; }
  done
  echo "$KIT no pass after 4 gates" >> $SUM
}
gate $1 $2 $3
git -C $FABLE_ROOT checkout -q -- . ; git -C $FABLE_ROOT clean -fdq -- rebuild/candidates/manual/pending
echo "GATE_A5_DONE $(date -u +%T) wt_gen4 $(git -C $FABLE_ROOT rev-parse --short=10 HEAD) status lines (incl. untracked): $(git -C $FABLE_ROOT status --porcelain --untracked-files=all | wc -l)" >> $SUM
