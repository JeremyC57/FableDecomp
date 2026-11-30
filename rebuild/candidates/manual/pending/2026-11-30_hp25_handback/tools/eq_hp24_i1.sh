#!/usr/bin/env bash
# eq_hp24_i1.sh: item 1 equiv_check over engine/NPlayerGui_CDrawMeleeActionButtonEffects.h's includer closure (hclosure, HEAD tree): HEAD v new,
# then HEAD v token tree (inc_tok1 = inc_new1 + `typedef int FableHp24PlantedToken1;` after the guard), then noflag_why on the token tree.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP25
export S=$A; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
E=tools/decomp_pipeline/linux_lane/lane_tools/lane_merge/equiv_check.py
timeout 900 python3 -I -B $E $A/work/inc_head $A/work/inc_new1 $A/evidence/i1/equiv_real.tsv $A/work/clos_i1.txt > $A/evidence/i1/equiv_real.log 2>&1
timeout 900 python3 -I -B $E $A/work/inc_head $A/work/inc_tok1 $A/evidence/i1/equiv_tok.tsv $A/work/clos_i1.txt > $A/evidence/i1/equiv_tok.log 2>&1
timeout 900 python3 -I -B $A/tools/noflag_why.py $A/work/inc_tok1 $A/work/clos_i1.txt engine/NPlayerGui_CDrawMeleeActionButtonEffects.h > $A/evidence/i1/noflag_why.txt 2>&1
echo EQDONE > $A/work/eq_i1.done
