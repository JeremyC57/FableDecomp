#!/usr/bin/env bash
# link_hp21_i1.sh (HP21 item 1): HEAD census objects of the GetAirResistance definer 0x006AFDE0 and binders 0x008E5670 / 0x008E5FB0 (catalog
# flags, root_head), then the definer link: set + 0x00724010 HEAD v new, and the control (new + a copy of the 0x006AFDE0 object: one strong
# external ?GetAirResistance@CTCPhysicsBase@@QBEMXZ). Stated before the run: HEAD dups 0, new dups 0, added 0; control exactly +1 (that symbol);
# HEAD leaves ?GetAirResistance@CTCPhysicsStandard@@QAEMXZ unresolved, new resolves ?GetAirResistance@CTCPhysicsBase@@QBEMXZ to 0x006AFDE0's object.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP25
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
C=$A/work/cen_l1; FABLE_ROOT=$A/work/root_head python3 -I -B $A/tools/census_cc.py $C $A/work/link1_set.txt > $A/work/cen_l1.out 2>&1
mkdir -p $A/work/plant1; cp $C/006afde0.obj $A/work/plant1/006afde0_copy.obj
O=$A/work/link1; mkdir -p $O; L=""; for a in $(cat $A/work/link1_set.txt); do L="$L $C/$a.obj"; done
timeout 900 python3 -I -B $A/tools/link_dups.py $O unit $L $A/work/obj_i1/head_00724010.obj -- $L $A/work/obj_i1/new_00724010.obj > $O/unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $O control $L $A/work/obj_i1/new_00724010.obj -- $L $A/work/obj_i1/new_00724010.obj $A/work/plant1/006afde0_copy.obj > $O/control.txt 2>&1
echo JOBDONE > $A/work/link1.done
