#!/bin/bash
# gate.sh KITNAME : reset wt_p2_root to origin/FullDecomp, place the kit, run the shared gate (OUT outside the tree)
source /tmp/claude-0/s/998039617953/scratchpad/p8_mc2.env
git -C $W reset -q --hard; git -C $W clean -fdq -- rebuild ghidra_out docs tools
git -C $W fetch -q origin FullDecomp && git -C $W checkout -q --detach FETCH_HEAD
KN=$1; P=$W/rebuild/candidates/manual/pending/2026-12-18_autoport; mkdir -p $P; rm -rf $P/$KN; cp -r $S/missing_code/kits/$KN $P/$KN
git -C $W rev-parse HEAD > $FABLE_P5_WORK/gate_$KN.base
cd $W && nice -n 10 bash $FABLE_GATE_SLOT bash $LT/coordinator/kit/land_check.sh $P/$KN $FABLE_P5_WORK/gate_$KN
