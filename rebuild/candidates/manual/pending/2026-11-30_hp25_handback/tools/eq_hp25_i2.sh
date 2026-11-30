#!/usr/bin/env bash
# eq_hp25_i2.sh: item 2 equiv_check over the includer closure of the three edited headers (engine/CDrawMiniMap.h, NPlayerGui_CDrawHealth.h,
# NPlayerGui_CDrawSpiritTargetingCursor.h; hclosure on the HEAD tree, 24 rows): HEAD v new (inc_new2), then HEAD v token tree (inc_tok2 =
# inc_new2 + `typedef int FableHp25PlantedToken<N>;` after each guard), then noflag_why per header on the token tree.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP25
export S=$A; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
E=tools/decomp_pipeline/linux_lane/lane_tools/lane_merge/equiv_check.py
timeout 900 python3 -I -B $E $A/work/inc_head $A/work/inc_new2 $A/evidence/i2/equiv_real.tsv $A/work/clos_i2.txt > $A/evidence/i2/equiv_real.log 2>&1
timeout 900 python3 -I -B $E $A/work/inc_head $A/work/inc_tok2 $A/evidence/i2/equiv_tok.tsv $A/work/clos_i2.txt > $A/evidence/i2/equiv_tok.log 2>&1
for h in CDrawMiniMap NPlayerGui_CDrawHealth NPlayerGui_CDrawSpiritTargetingCursor; do
  timeout 900 python3 -I -B $A/tools/noflag_why.py $A/work/inc_tok2 $A/work/clos_i2_$h.txt engine/$h.h > $A/evidence/i2/noflag_why_$h.txt 2>&1
done
echo EQDONE > $A/work/eq_i2.done
