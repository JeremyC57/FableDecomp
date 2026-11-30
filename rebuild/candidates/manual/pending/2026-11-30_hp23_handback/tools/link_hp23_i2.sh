#!/usr/bin/env bash
# link_hp23_i2.sh (HP23 item 2): HEAD census objects (catalog flags, root_head) of the 38 landed text namers of CDrawAbilityButtons, the
# DeleteData<AB> binder 0x004439C0, Reset<AB> 0x00444980, ~vector<CEnginePrimitiveHandle> 0x00440C40 and the handle rows 0x0041C4A0 /
# 0x0041BE70 / 0x0041C500; symscan of the drawer families over them; then the definer link HEAD v new and the control
# (+ work/plant/ab_plant.obj, one strong ??1CDrawAbilityButtons@NPlayerGui@@QAE@XZ).
# Stated before the run (R504-8): new duplicates = HEAD's tuples, added 0 (the DEFs the unit objects gain are pick-any COMDATs; the strong DEFs
# lost are the two stand-in selves); control exactly +1, ??1CDrawAbilityButtons@NPlayerGui@@QAE@XZ (v the HP23 plant).
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP23
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
C=$A/work/cen_l2; mkdir -p $C
FABLE_ROOT=$A/work/root_head python3 -I -B $A/tools/census_cc.py $C $A/work/link2_set.txt > $A/work/cen_l2.out 2>&1
python3 -I -B $A/tools/symscan.py $C $A/work/link2_set.txt $A/evidence/i2/symscan_cen_l2.tsv > /dev/null 2>&1
FABLE_ROOT=$A/work/root_new2 timeout 900 python3 -I -B $A/tools/ccl.py $A/work/plant/ab_plant.cpp $A/work/plant/ab_plant.obj > $A/work/plant/ab_plant.log 2>&1
O=$A/work/obj_i2; L=$A/work/link2; mkdir -p $L; S2=""; for a in $(cat $A/work/link2_set.txt); do S2="$S2 $C/$a.obj"; done
timeout 900 python3 -I -B $A/tools/link_dups.py $L unit $S2 $O/head_00441ee0.obj $O/head_00442f00.obj -- $S2 $O/new_00441ee0.obj $O/new_00442f00.obj > $L/unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $L control $S2 $O/new_00441ee0.obj $O/new_00442f00.obj -- $S2 $O/new_00441ee0.obj $O/new_00442f00.obj $A/work/plant/ab_plant.obj > $L/control.txt 2>&1
echo JOBDONE > $A/work/link2.done
