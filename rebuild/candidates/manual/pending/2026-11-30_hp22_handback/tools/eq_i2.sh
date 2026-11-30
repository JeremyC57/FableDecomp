#!/usr/bin/env bash
# eq_i2.sh: item 2 equiv_check over NPlayerGui_CDrawSpiritTargetingCursor.h's includer closure (hclosure, HEAD tree): HEAD copy v new copy, then HEAD v a token tree.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP22
export S=$A; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
E=tools/decomp_pipeline/linux_lane/lane_tools/lane_merge/equiv_check.py
timeout 900 python3 -I -B $E $A/work/inc_head $A/work/inc_new $A/evidence/i2/equiv_real.tsv $A/work/clos_stc.txt > $A/evidence/i2/equiv_real.log 2>&1
timeout 900 python3 -I -B $E $A/work/inc_head $A/work/inc_tok $A/evidence/i2/equiv_tok.tsv $A/work/clos_stc.txt > $A/evidence/i2/equiv_tok.log 2>&1
echo EQDONE > $A/work/eq_i2.done
