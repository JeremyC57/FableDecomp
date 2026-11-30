#!/usr/bin/env bash
# job_i3.sh (HP20): 0x0056FAD7 payloads HEAD v new, grades STRICT=0 / strict / strict leaf; then the HEAD census of the link set and the
# definer link HEAD v new + control (a copy of the new object: one strong external definition, ?OpenInventory@CTCInventoryExperience@@QAEXXZ,
# expected +1). Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP25
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
P=$A/work/pay_i3
python3 -I -B $A/tools/mkpair.py $P 0056fad7=$A/rows/i3/0056fad7.cpp > $A/work/mkpair_i3.log 2>&1
STRICT=0 bash $A/tools/gradepair.sh $P $A/work/g_i3n 0056fad7
bash $A/tools/gradepair.sh $P $A/work/g_i3s 0056fad7
LANDVERIFY_STRICT_LEAF=1 STRICT=0 ROOTDIR=$A/work/root_new bash $A/tools/grade.sh $P/new $A/work/g_i3sl/new 0056fad7
FABLE_ROOT=$A/work/root_head python3 -I -B $A/tools/census_cc.py $A/work/cen_l3 $A/work/link3_set.txt > $A/work/cen_l3.out 2>&1
mkdir -p $A/work/plant3; cp $A/work/obj_i3/0056fad7.obj $A/work/plant3/0056fad7_new_copy.obj
O=$A/evidence/i3/link; mkdir -p $O; L=""; for a in $(cat $A/work/link3_set.txt); do L="$L $A/work/cen_l3/$a.obj"; done
timeout 900 python3 -I -B $A/tools/link_dups.py $O unit $L $A/work/cen_i3/0056fad7.obj -- $L $A/work/obj_i3/0056fad7.obj > $O/unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $O control $L $A/work/obj_i3/0056fad7.obj -- $L $A/work/obj_i3/0056fad7.obj $A/work/plant3/0056fad7_new_copy.obj > $O/control.txt 2>&1
echo JOBDONE > $A/work/job_i3.done
