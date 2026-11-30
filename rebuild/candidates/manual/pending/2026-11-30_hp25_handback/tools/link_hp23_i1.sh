#!/usr/bin/env bash
# link_hp23_i1.sh (HP23 item 1): HEAD census objects (catalog flags, root_head) of 0x004C7AC0 (keeps ?AddToRenderList@CThing@@QAEXXZ),
# 0x008E5670 (PerformForceUpdates IAE), the PerformForceUpdates callers 0x008E5D40 / 0x00725C40 / 0x00726CE0 and the AddToRenderList table
# witness 0x004BF9E0; then the definer link: set + 0x008E5F00 / 0x008E5FB0 HEAD v new, and the control (new + plant = a copy of the new
# 0x008E5F00 object: one strong ?ApplyGravitationalForces@CTCPhysicsStandard@@IAEXXZ; its other DEFs are pick-any).
# Stated before the run (R504-8): HEAD has the strong duplicate ?AddToRenderList@CThing@@QAEXXZ (0x004C7AC0 v 0x008E5FB0) plus whatever HEAD
# debt the set carries; new = HEAD minus that one, added 0; control exactly +1, ?ApplyGravitationalForces@CTCPhysicsStandard@@IAEXXZ.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP25
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
C=$A/work/cen_l1; FABLE_ROOT=$A/work/root_head python3 -I -B $A/tools/census_cc.py $C $A/work/link1_set.txt > $A/work/cen_l1.out 2>&1
mkdir -p $A/work/plant1; cp $A/work/obj_i1/new_008e5f00.obj $A/work/plant1/agf_plant.obj
O=$A/work/link1; mkdir -p $O; L=""; for a in $(cat $A/work/link1_set.txt); do L="$L $C/$a.obj"; done
H="$A/work/obj_i1/head_008e5f00.obj $A/work/obj_i1/head_008e5fb0.obj"; N="$A/work/obj_i1/new_008e5f00.obj $A/work/obj_i1/new_008e5fb0.obj"
timeout 900 python3 -I -B $A/tools/link_dups.py $O unit $L $H -- $L $N > $O/unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $O control $L $N -- $L $N $A/work/plant1/agf_plant.obj > $O/control.txt 2>&1
echo JOBDONE > $A/work/link1.done
