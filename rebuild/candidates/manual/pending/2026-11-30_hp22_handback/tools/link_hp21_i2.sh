#!/usr/bin/env bash
# link_hp21_i2.sh (HP21 item 2): HEAD census objects (catalog flags, root_head) of every other landed text namer of CDrawHealth (25 rows),
# the stand-in DeleteData row 0x00443500, the ~vector<CEnginePrimitiveHandle> row 0x00440C40 and the R508-2 control row 0x0043A570 (~CPlayerGui);
# symscan of the Health family names; then the definer link: set + the 3 unit rows HEAD v new, and the control (new + work/plant/health_plant.obj,
# one strong ??1CDrawHealth@NPlayerGui@@QAE@XZ).
# Stated before the run (R504-8): new duplicates = HEAD's tuples, added 0 (every symbol the unit objects gain is a pick-any COMDAT, and the
# strong DEF lost is the scaffolding ?DestroyCandidate@@YAXPAVCDrawHealth@NPlayerGui@@@Z, defined nowhere else); control exactly +1 (??1CDrawHealth).
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP22
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
C=$A/work/cen_l2; FABLE_ROOT=$A/work/root_head python3 -I -B $A/tools/census_cc.py $C $A/work/link2_set.txt > $A/work/cen_l2.out 2>&1
FABLE_ROOT=$A/work/root_new timeout 900 python3 -I -B $A/tools/ccl.py $A/work/plant/health_plant.cpp $A/work/plant/health_plant.obj > $A/work/plant/health_plant.log 2>&1
O=$A/work/link2; mkdir -p $O; L=""; for a in $(cat $A/work/link2_set.txt); do L="$L $C/$a.obj"; done
H="$A/work/obj_i2/head_00441800.obj $A/work/obj_i2/head_00442960.obj $A/work/obj_i2/head_00444050.obj"
N="$A/work/obj_i2/new_00441800.obj $A/work/obj_i2/new_00442960.obj $A/work/obj_i2/new_00444050.obj"
timeout 900 python3 -I -B $A/tools/link_dups.py $O unit $L $H -- $L $N > $O/unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $O control $L $N -- $L $N $A/work/plant/health_plant.obj > $O/control.txt 2>&1
echo JOBDONE > $A/work/link2.done
