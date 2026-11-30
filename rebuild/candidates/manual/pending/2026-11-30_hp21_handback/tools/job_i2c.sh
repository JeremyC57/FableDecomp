#!/usr/bin/env bash
# job_i2c.sh (HP20): 0x00441870 respin (the whole-class CCountedPointer<CDrawStamina> instantiation dropped): payload, grades
# STRICT=0 / strict / strict leaf, then the definer link rerun on the final objects (expected: added 0; control +2, ??1CDrawStamina and
# ??1CDrawSpiritTargetingCursor). Link images stay in work/.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP21
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
P=$A/work/pay_i2c
python3 -I -B $A/tools/mkpair.py $P 00441870=$A/rows/i2/00441870.cpp > $A/work/mkpair_i2c.log 2>&1
STRICT=0 bash $A/tools/gradepair.sh $P $A/work/g_i2cn 00441870
bash $A/tools/gradepair.sh $P $A/work/g_i2cs 00441870
LANDVERIFY_STRICT_LEAF=1 STRICT=0 ROOTDIR=$A/work/root_new bash $A/tools/grade.sh $P/new $A/work/g_i2csl/new 00441870
O=$A/work/link_i2c; mkdir -p $O; L=""
for a in $(cat $A/work/link_set.txt); do [ -f $A/work/cen_dr/$a.obj ] && L="$L $A/work/cen_dr/$a.obj" || L="$L $A/work/cen_dd/$a.obj"; done
for a in $(cat $A/work/link_add.txt); do L="$L $A/work/cen_la/$a.obj"; done
H="$A/work/cen_dr/00441870.obj $A/work/cen_dd/00442980.obj $A/work/cen_dr/00442190.obj $A/work/cen_dd/00443080.obj"
N="$A/work/obj_i2/00441870.obj $A/work/obj_i2/00442980.obj $A/work/obj_i2/00442190.obj $A/work/obj_i2/00443080.obj"
timeout 900 python3 -I -B $A/tools/link_dups.py $O unit $L $H -- $L $N > $O/unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $O control $L $N -- $L $N $A/work/plant/dtor_plant.obj > $O/control.txt 2>&1
echo JOBDONE > $A/work/job_i2c.done
