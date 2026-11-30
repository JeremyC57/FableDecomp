#!/usr/bin/env bash
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF520
export S=$A; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
E=tools/decomp_pipeline/linux_lane/lane_tools/lane_merge/equiv_check.py
timeout 900 python3 -I -B $E $A/work/inc_head $A/work/inc_new $A/evidence/i3/equiv_real_final.tsv $A/work/clos_union.txt > $A/evidence/i3/equiv_real_final.log 2>&1
timeout 900 python3 -I -B $E $A/work/inc_head $A/work/inc_tok2 $A/evidence/i3/equiv_tok_cpg.tsv $A/work/clos_cpg.txt > $A/evidence/i3/equiv_tok_cpg.log 2>&1
echo EQDONE > $A/work/eq_i3.done
