#!/usr/bin/env bash
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF517
export S=$A; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
E=tools/decomp_pipeline/linux_lane/lane_tools/lane_merge/equiv_check.py
timeout 900 python3 -I -B $E $A/work/inc_head $A/work/inc_new $A/evidence/i2/equiv_real.tsv $A/work/closure_i2.txt > $A/evidence/i2/equiv_real.log 2>&1
timeout 900 python3 -I -B $E $A/work/inc_head $A/work/inc_tok2 $A/evidence/i2/equiv_tok.tsv $A/work/closure_i2.txt > $A/evidence/i2/equiv_tok.log 2>&1
echo EQDONE > $A/work/eq_i2.done
