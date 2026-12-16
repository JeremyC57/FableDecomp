#!/bin/bash
# replay_dw.sh KIT OUT : the real shared gate with P4B_TOOLS_DW overlaid (patched land_check.sh + datum_witness.py from $S/p4b/tools_dw/b),
# on agent B's worktree at the tip with the kit placed; records the datum_witnesses.tsv diff the gated tree holds (what the landing commits).
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; export S
bash $S/p4b/reset.sh $1 || exit 1
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$S/wt_p4b W=$S/wt_p4b; cd $FABLE_ROOT
KK=tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit
{ echo "FABLE_ROOT=$FABLE_ROOT GATED_AT=$(git rev-parse --short=10 HEAD) (P4B_TOOLS_DW overlaid)"; cp $S/p4b/tools_dw/b/land_check.sh $S/p4b/tools_dw/b/datum_witness.py $KK/
  git -c user.name=replay -c user.email=replay@localhost commit -q -m 'replay overlay (local, never pushed)' -- $KK && echo "overlay committed locally (never pushed)"
  nice -n 5 bash rebuild/candidates/manual/pending/2026-12-15_plan3/$1/land_check.sh $2
  echo "--- gated tree: rebuild/oracles/datum_witnesses.tsv diff (what fin.sh would commit)"; git diff -U0 -- rebuild/oracles/datum_witnesses.tsv | grep '^[+-]' | cut -c1-200; } > $2.log 2>&1
echo "rc=$?"; grep -E 'GATES_PASS|CHAIN_STOP|datum witnesses|moves' $2.log | head
cd $FABLE_ROOT; git reset -q --hard origin/FullDecomp; git clean -fdq -- rebuild tools ghidra_out
