#!/usr/bin/env bash
# link_hp23_i3.sh (HP23 item 3): HEAD census objects (catalog flags, root_head) of the 41 landed text namers of CDrawGuildSeal (less the unit row 0x00444ED0), the
# DeleteData<GS> binder 0x004454E0, Reset<GS> 0x00445520, the ~deque<pair<CCharString,long> > row 0x004432B0, its _M_destroy_nodes 0x0043F560 and
# ~vector<CEnginePrimitiveHandle> 0x00440C40; symscan of the drawer families over them; then the definer link HEAD v new and the control
# (+ work/plant/gs_plant.obj, one strong ??1CDrawGuildSeal@NPlayerGui@@QAE@XZ).
# Stated before the run (R504-8): new duplicates = HEAD's tuples, added 0 (the DEFs the unit objects gain are pick-any COMDATs; the strong DEFs
# lost are the two stand-in selves); control exactly +1, ??1CDrawGuildSeal@NPlayerGui@@QAE@XZ (v the HP23 plant).
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP24
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
C=$A/work/cen_l3; mkdir -p $C
FABLE_ROOT=$A/work/root_head python3 -I -B $A/tools/census_cc.py $C $A/work/link3_set.txt > $A/work/cen_l3.out 2>&1
python3 -I -B $A/tools/symscan.py $C $A/work/link3_set.txt $A/evidence/i3/symscan_cen_l3.tsv > /dev/null 2>&1
FABLE_ROOT=$A/work/root_new3 timeout 900 python3 -I -B $A/tools/ccl.py $A/work/plant/gs_plant.cpp $A/work/plant/gs_plant.obj > $A/work/plant/gs_plant.log 2>&1
O=$A/work/obj_i3; L=$A/work/link3; mkdir -p $L; S2=""; for a in $(cat $A/work/link3_set.txt); do S2="$S2 $C/$a.obj"; done
timeout 900 python3 -I -B $A/tools/link_dups.py $L unit $S2 $O/head_00444ed0.obj $O/head_00445390.obj -- $S2 $O/new_00444ed0.obj $O/new_00445390.obj > $L/unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $L control $S2 $O/new_00444ed0.obj $O/new_00445390.obj -- $S2 $O/new_00444ed0.obj $O/new_00445390.obj $A/work/plant/gs_plant.obj > $L/control.txt 2>&1
echo JOBDONE > $A/work/link3.done
