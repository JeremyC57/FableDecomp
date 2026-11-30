#!/usr/bin/env bash
# job_i2b.sh (HP20, advisor follow-up): HEAD census of 0x004406D0 / 0x00440C40 (rows at the unit objects' addressed ~vector copies) and
# the R508-2 control 0x0043A570; the definer link rerun with them (expected: added 0; control +2, ??1CDrawStamina and
# ??1CDrawSpiritTargetingCursor); then the STC rows compiled through root_head (header independence). Link images stay in work/.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP22
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
FABLE_ROOT=$A/work/root_head python3 -I -B $A/tools/census_cc.py $A/work/cen_la $A/work/link_add.txt > $A/work/cen_la.out 2>&1
O=$A/work/link_i2b; mkdir -p $O; L=""
for a in $(cat $A/work/link_set.txt); do [ -f $A/work/cen_dr/$a.obj ] && L="$L $A/work/cen_dr/$a.obj" || L="$L $A/work/cen_dd/$a.obj"; done
for a in $(cat $A/work/link_add.txt); do L="$L $A/work/cen_la/$a.obj"; done
H="$A/work/cen_dr/00441870.obj $A/work/cen_dd/00442980.obj $A/work/cen_dr/00442190.obj $A/work/cen_dd/00443080.obj"
N="$A/work/obj_i2/00441870.obj $A/work/obj_i2/00442980.obj $A/work/obj_i2/00442190.obj $A/work/obj_i2/00443080.obj"
timeout 900 python3 -I -B $A/tools/link_dups.py $O unit $L $H -- $L $N > $O/unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $O control $L $N -- $L $N $A/work/plant/dtor_plant.obj > $O/control.txt 2>&1
R=$A/rows/i2; bash $A/tools/ccs.sh head $A/work/obj_i2h $R/00442190.cpp=00442190 $R/00443080.cpp=00443080
echo JOBDONE > $A/work/job_i2b.done
