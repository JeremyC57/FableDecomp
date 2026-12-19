#!/bin/bash
# gate.sh KITNAME : copy the kit into wt_p2_root and run the shared gate (gate slot, nice 10); OUT = $FABLE_P5_WORK/gate/KITNAME
source $S/p8_mch.env; M=$S/wt_p2_root; KN=$1
git -C $M reset -q --hard; git -C $M clean -fdq -- rebuild ghidra_out docs tools naming
git -C $S/wt_p2_root fetch -q origin FullDecomp && git -C $S/wt_p2_root checkout -q --detach FETCH_HEAD || { echo checkout failed; exit 3; }
P=$M/rebuild/candidates/manual/pending/2026-12-19_mch; mkdir -p $P; rm -rf $P/$KN; cp -r $MC/kits/$KN $P/$KN; mkdir -p $FABLE_P5_WORK/gate
cd $M && $FABLE_GATE_SLOT nice -n 10 bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/land_check.sh $P/$KN $FABLE_P5_WORK/gate/$KN > $FABLE_P5_WORK/gate/$KN.log 2>&1
echo rc=$? ; tail -3 $FABLE_P5_WORK/gate/$KN.log
