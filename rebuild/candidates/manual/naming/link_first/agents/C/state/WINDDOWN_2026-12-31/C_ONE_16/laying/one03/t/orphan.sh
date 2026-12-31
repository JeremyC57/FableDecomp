#!/bin/bash
# orphan.sh KIT: gate step 3d before the sha (main, 2026-12-28): the pre-check on the finished stage, then the gate's own orphan_check.py, unchanged, on the tree with the kit
# applied. W must be free; it is left clean. Ends "3D OK" or "3D STOP".
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; K=${1:?}; cd $W || exit 1
c() { git reset -q; git checkout -q -- .; git clean -fdq rebuild ghidra_out; }
c; git checkout -q --detach origin/FullDecomp-C; python3 $L/v12/one03/t/mirror.py $KITS/$K $W/rebuild/candidates/manual/naming/link_first/agents/C/kits/$K; bash $L/v12/one03/t/gate.sh pre $K
tail -n 1 $L/$K.precheck.log | grep -q PRECHECK_PASS || { c; echo "3D STOP: the pre-check does not pass"; exit 1; }
O=$L/run_pre_$K; mkdir -p $O; git show HEAD:rebuild/oracles/self_symbols.tsv > $O/self_symbols_head.tsv; git show HEAD:rebuild/oracles/reloc_bindings.tsv > $O/reloc_bindings_head.tsv
git diff --quiet HEAD -- rebuild/oracles/self_symbols.tsv && [ -s $KITS/$K/SELF_SYMBOLS.tsv ] && { c; echo "3D STOP: the kit's tables are not applied in W"; exit 1; }
ORPHAN_JOBS=2 nice -n 10 python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/orphan_check.py $K $O $O/self_symbols_head.tsv $O/reloc_bindings_head.tsv $(cat $KITS/$K/rows.txt) > $O/ORPHAN.txt 2>&1; r=$?
cat $O/ORPHAN.txt | cut -c1-300; grep -P '\t(ORPHAN|COMPILE_FAIL|booked, shape DIFFERENT)$' $O/ORPHANS.tsv | cut -c1-260; rm -rf "${O:?}/orphan"; c; [ $r = 0 ] && echo "3D OK" || { echo "3D STOP"; exit 1; }
