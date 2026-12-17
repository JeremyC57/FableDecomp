#!/bin/bash
# P5C_RD_1 build: respell_batch prep + edit_rd.py + build --headers in wt_p4c1 (run under gate_slot)
S=/tmp/claude-0/s/998039617953/scratchpad; export S; R=$S/p4c/rd; cd $S/wt_p4c1
git reset -q --hard; git clean -fdq -- rebuild tools ghidra_out; git fetch -q origin FullDecomp; git checkout -q --detach origin/FullDecomp || exit 1
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$S/wt_p4c1 W=$S/wt_p4c1; echo "AT=$(git rev-parse --short=10 HEAD)"
RB=tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py
rm -rf $R/out; python3 $RB prep $R/RD.tsv $R/out --cache $R/cache 2>&1 | tail -5
python3 $R/edit_rd.py $S/wt_p4c1 | wc -l
nice -n 5 python3 $RB build $R/RD.tsv $R/out --headers --kit-id P5C_RD_1 --cache $R/cache 2>&1 | tail -25
echo BUILD_END
