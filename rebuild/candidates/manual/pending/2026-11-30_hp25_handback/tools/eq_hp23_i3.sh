#!/usr/bin/env bash
# eq_hp23_i3.sh: item 3 equiv_check over engine/NPlayerGui_CDrawGuildSeal.h's includer closure (hclosure, HEAD tree): HEAD v new, then HEAD v token tree
# (inc_tok3 = inc_new3 + `typedef int FableHp23PlantedToken3;` after the guard), then noflag_why on the token tree.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP25
export S=$A; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
E=tools/decomp_pipeline/linux_lane/lane_tools/lane_merge/equiv_check.py
timeout 900 python3 -I -B $E $A/work/inc_head $A/work/inc_new3 $A/evidence/i3/equiv_real.tsv $A/work/clos_i3.txt > $A/evidence/i3/equiv_real.log 2>&1
timeout 900 python3 -I -B $E $A/work/inc_head $A/work/inc_tok3 $A/evidence/i3/equiv_tok.tsv $A/work/clos_i3.txt > $A/evidence/i3/equiv_tok.log 2>&1
timeout 900 python3 -I -B $A/tools/noflag_why.py $A/work/inc_tok3 $A/work/clos_i3.txt engine/NPlayerGui_CDrawGuildSeal.h > $A/evidence/i3/noflag_why.txt 2>&1
echo EQDONE > $A/work/eq_i3.done
