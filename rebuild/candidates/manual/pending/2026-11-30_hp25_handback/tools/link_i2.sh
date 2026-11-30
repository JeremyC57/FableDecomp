#!/usr/bin/env bash
# link_i2.sh (HP20): definer link HEAD v new for the two dtor units (link set work/link_set.txt, HEAD census objects), then the control
# (+ work/plant/dtor_plant.obj: 2 strong defs, ??1CDrawStamina and ??1CDrawSpiritTargetingCursor), and the ??_7 plant compile.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP25
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
FABLE_ROOT=$A/work/root_head timeout 900 python3 -I -B $A/tools/ccl.py $A/work/plant/dtor_plant.cpp $A/work/plant/dtor_plant.obj > $A/work/plant/dtor_plant.log 2>&1
FABLE_ROOT=$A/work/root_new timeout 900 python3 -I -B $A/tools/ccl.py $A/work/plant/vt_plant.cpp $A/work/plant/vt_plant.obj > $A/work/plant/vt_plant.log 2>&1
O=$A/evidence/i2/link; mkdir -p $O; L=""
for a in $(cat $A/work/link_set.txt); do [ -f $A/work/cen_dr/$a.obj ] && L="$L $A/work/cen_dr/$a.obj" || L="$L $A/work/cen_dd/$a.obj"; done
H="$A/work/cen_dr/00441870.obj $A/work/cen_dd/00442980.obj $A/work/cen_dr/00442190.obj $A/work/cen_dd/00443080.obj"
N="$A/work/obj_i2/00441870.obj $A/work/obj_i2/00442980.obj $A/work/obj_i2/00442190.obj $A/work/obj_i2/00443080.obj"
timeout 900 python3 -I -B $A/tools/link_dups.py $O unit $L $H -- $L $N > $O/unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $O control $L $N -- $L $N $A/work/plant/dtor_plant.obj > $O/control.txt 2>&1
echo LINKDONE > $A/work/link_i2.done
