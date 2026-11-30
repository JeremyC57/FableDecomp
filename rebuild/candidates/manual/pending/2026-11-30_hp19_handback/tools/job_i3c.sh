#!/usr/bin/env bash
# job_i3c.sh (HP19): census objects 0x004437C0 0x00440C40 0x00CD2D0B 0x0043A570 (HEAD), strict-leaf grade of the new 0x00442CC0,
# then the hp19_dsu_dtor link rerun with the larger set and its control. Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP19
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
FABLE_ROOT=$A/work/root_head python3 -I -B $A/tools/census_cc.py $A/work/census3 $A/work/cen_i3c.txt > $A/work/census_i3c.out 2>&1
LANDVERIFY_STRICT_LEAF=1 STRICT=0 ROOTDIR=$A/work/root_new bash $A/tools/grade.sh $A/work/pay_i3/new $A/work/g_i3sl/new 00442cc0 00441b90
C=$A/work/census3; O=$A/evidence/i3/link; mkdir -p $O
L=""; for a in 0043b570 00442d50 $(cat $A/work/cen_i3b.txt) $(cat $A/work/cen_i3c.txt); do L="$L $C/$a.obj"; done
H="$C/00441b90.obj $C/00442cc0.obj"; N="$A/work/obj_i3/new_00441b90.obj $A/work/obj_i3/new_00442cc0.obj"
timeout 900 python3 -I -B $A/tools/link_dups.py $O unit2 $L $H -- $L $N > $O/unit2.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $O control2 $L $N -- $L $N $A/work/plant/dtor_plant.obj > $O/control2.txt 2>&1
echo JOBDONE > $A/work/job_i3c.done
