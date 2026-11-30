#!/usr/bin/env bash
# eq_hp23_i2.sh: item 2 equiv_check over engine/NPlayerGui_CDrawAbilityButtons.h's includer closure (hclosure, HEAD tree): HEAD v new, then HEAD v token tree
# (inc_tok2 = inc_new2 + `typedef int FableHp23PlantedToken2;` after the guard), then noflag_why on the token tree.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP25
export S=$A; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
E=tools/decomp_pipeline/linux_lane/lane_tools/lane_merge/equiv_check.py
timeout 900 python3 -I -B $E $A/work/inc_head $A/work/inc_new2 $A/evidence/i2/equiv_real.tsv $A/work/clos_i2.txt > $A/evidence/i2/equiv_real.log 2>&1
timeout 900 python3 -I -B $E $A/work/inc_head $A/work/inc_tok2 $A/evidence/i2/equiv_tok.tsv $A/work/clos_i2.txt > $A/evidence/i2/equiv_tok.log 2>&1
timeout 900 python3 -I -B $A/tools/noflag_why.py $A/work/inc_tok2 $A/work/clos_i2.txt engine/NPlayerGui_CDrawAbilityButtons.h > $A/evidence/i2/noflag_why.txt 2>&1
echo EQDONE > $A/work/eq_i2.done
