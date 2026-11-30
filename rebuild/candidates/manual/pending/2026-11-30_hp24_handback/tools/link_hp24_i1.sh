#!/usr/bin/env bash
# link_hp24_i1.sh (HP24 item 1): HEAD census objects (catalog flags, root_head) of the 22 other landed text namers of CDrawMeleeActionButtonEffects
# (r449d_melee.tsv less the unit rows), ~vector<CEnginePrimitiveHandle> 0x00440C40 and 0x00656E6F (the other definer of the old ??_G stand-in
# spelling); symscan of the drawer families over them; then the definer link HEAD v new and the control (+ work/plant/melee_plant.obj, one
# strong ??1CDrawMeleeActionButtonEffects@NPlayerGui@@QAE@XZ).
# Stated before the run (R504-8): new duplicates = HEAD's less ?vector_deleting_destructor@CLandscapeBackgroundPatch@@QAEPAXI@Z (HEAD
# 0x00443010 v 0x00656E6F, if HEAD reports it), added 0 (the DEFs the unit objects gain are pick-any COMDATs; the strong DEFs lost are the
# stand-in self of 0x00443010 and 0x004420D0's DestroyMeleeActionButtonEffects); control exactly +1, ??1CDrawMeleeActionButtonEffects@NPlayerGui@@QAE@XZ.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP24
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
C=$A/work/cen_l1; mkdir -p $C
FABLE_ROOT=$A/work/root_head python3 -I -B $A/tools/census_cc.py $C $A/work/link1_set.txt > $A/work/cen_l1.out 2>&1
python3 -I -B $A/tools/symscan.py $C $A/work/link1_set.txt $A/evidence/i1/symscan_cen_l1.tsv > /dev/null 2>&1
FABLE_ROOT=$A/work/root_new1 timeout 900 python3 -I -B $A/tools/ccl.py $A/work/plant/melee_plant.cpp $A/work/plant/melee_plant.obj > $A/work/plant/melee_plant.log 2>&1
O=$A/work/obj_i1; L=$A/work/link1; mkdir -p $L; S2=""; for a in $(cat $A/work/link1_set.txt); do S2="$S2 $C/$a.obj"; done
timeout 900 python3 -I -B $A/tools/link_dups.py $L unit $S2 $O/head_004420d0.obj $O/head_00443010.obj -- $S2 $O/new2_004420d0.obj $O/new2_00443010.obj > $L/unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $L control $S2 $O/new2_004420d0.obj $O/new2_00443010.obj -- $S2 $O/new2_004420d0.obj $O/new2_00443010.obj $A/work/plant/melee_plant.obj > $L/control.txt 2>&1
echo JOBDONE > $A/work/link1.done
