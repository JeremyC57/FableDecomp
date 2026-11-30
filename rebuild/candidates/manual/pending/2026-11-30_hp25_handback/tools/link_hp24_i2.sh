#!/usr/bin/env bash
# link_hp24_i2.sh (HP24 item 2): HEAD census objects (catalog flags, root_head) of the 39 other landed text namers of CDrawMiniMap
# (r449d_minimap.tsv less the unit rows), ~vector<CEnginePrimitiveHandle> 0x00440C40, ~CMiniMapDisplay 0x00442610, ~CCharString 0x0099EAE0,
# DeleteData<MiniMap> 0x00445350, Reset 0x00445400, the ctor 0x0064E83F and 0x0043B570; symscan of the drawer families over them; then the
# definer link HEAD v new and the control (+ work/plant/mm_plant.obj, one strong ??1CDrawMiniMap@NPlayerGui@@QAE@XZ).
# Stated before the run (R504-8): new duplicates = HEAD's, added 0 (the DEFs the unit objects gain are pick-any COMDATs; the strong DEFs lost
# are the two stand-in selves ?ClearPrimitiveHandles@@YIXPAVCMiniMapDisplay@@@Z and ?VecDel@T@@QAEPAXI@Z, if HEAD reports either);
# control exactly +1, ??1CDrawMiniMap@NPlayerGui@@QAE@XZ (v a pick-any copy, if any census object emits one, else v the unit's own).
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP25
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
C=$A/work/cen_l2; mkdir -p $C
FABLE_ROOT=$A/work/root_head python3 -I -B $A/tools/census_cc.py $C $A/work/link2_set.txt > $A/work/cen_l2.out 2>&1
python3 -I -B $A/tools/symscan.py $C $A/work/link2_set.txt $A/evidence/i2/symscan_cen_l2.tsv > /dev/null 2>&1
FABLE_ROOT=$A/work/root_new2 timeout 900 python3 -I -B $A/tools/ccl.py $A/work/plant/mm_plant.cpp $A/work/plant/mm_plant.obj > $A/work/plant/mm_plant.log 2>&1
O=$A/work/obj_i2; L=$A/work/link2; mkdir -p $L; S2=""; for a in $(cat $A/work/link2_set.txt); do S2="$S2 $C/$a.obj"; done
timeout 900 python3 -I -B $A/tools/link_dups.py $L unit $S2 $O/head_00443cf0.obj $O/head_00444e90.obj -- $S2 $O/new2_00443cf0.obj $O/new2_00444e90.obj > $L/unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $L control $S2 $O/new2_00443cf0.obj $O/new2_00444e90.obj -- $S2 $O/new2_00443cf0.obj $O/new2_00444e90.obj $A/work/plant/mm_plant.obj > $L/control.txt 2>&1
echo JOBDONE > $A/work/link2.done
