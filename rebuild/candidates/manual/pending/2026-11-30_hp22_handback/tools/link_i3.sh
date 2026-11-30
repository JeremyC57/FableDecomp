#!/usr/bin/env bash
# link_i3.sh (HP19): unit hp19_dsu_dtor definer link HEAD v new (0x00441B90 / 0x00442CC0 + HEAD census objects of the 14 other
# CDrawStatUpdates text namers), then the control (+ plant: one strong ??1CDrawStatUpdates).
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP22
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
FABLE_ROOT=$A/work/root_head timeout 900 python3 -I -B $A/tools/ccl.py $A/work/plant/dtor_plant.cpp $A/work/plant/dtor_plant.obj > $A/work/plant/dtor_plant.log 2>&1
C=$A/work/census3; O=$A/evidence/i3/link; mkdir -p $O
L=""; for a in 0043b570 00442d50 $(cat $A/work/cen_i3b.txt); do L="$L $C/$a.obj"; done
H="$C/00441b90.obj $C/00442cc0.obj"; N="$A/work/obj_i3/new_00441b90.obj $A/work/obj_i3/new_00442cc0.obj"
timeout 900 python3 -I -B $A/tools/link_dups.py $O unit $L $H -- $L $N > $O/unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $O control $L $N -- $L $N $A/work/plant/dtor_plant.obj > $O/control.txt 2>&1
echo LINKDONE > $A/work/link_i3.done
