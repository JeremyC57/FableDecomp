#!/usr/bin/env bash
# job_hp22_i2.sh (HP22): item 2: pk_all --leaf HEAD v new for 0x00441CB0 / 0x00442DA0; payloads and grades STRICT=0 / strict HEAD v new, strict
# leaf new; HEAD census objects of the 35 other landed namers of CDrawQuickAccessIcons + 0x00440C40 + 0x00443890 + 0x00444750 (root_head);
# then the definer link HEAD v new and the control (+ work/plant/qai_plant.obj, one strong ??1CDrawQuickAccessIcons).
# Stated before the run (R504-8): new duplicates = HEAD's tuples, added 0 (the DEFs the unit objects gain are pick-any COMDATs; the strong DEFs
# lost are the two stand-in selves); control exactly +1, ??1CDrawQuickAccessIcons@NPlayerGui@@QAE@XZ.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP25
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
O=$A/work/obj_i2; E=$A/evidence/i2/pk; R=$A/rows/i2
timeout 900 python3 -I -B $A/tools/pk_all.py $O/new_00441cb0.obj 00441cb0 --leaf='??1CDrawQuickAccessIcons@NPlayerGui@@QAE@XZ' --tsv --addrs=$A/work/addrs_dr.tsv > $E/pk_new_00441cb0.tsv 2>&1
timeout 900 python3 -I -B $A/tools/pk_all.py $O/new_00442da0.obj 00442da0 --leaf='??_GCDrawQuickAccessIcons@NPlayerGui@@QAEPAXI@Z' --tsv --addrs=$A/work/addrs_dr.tsv > $E/pk_new_00442da0.tsv 2>&1
timeout 900 python3 -I -B $A/tools/pk_all.py $O/head_00441cb0.obj 00441cb0 --leaf='??1CPrimitiveHandleSet_00441cb0@@QAE@XZ' --tsv --addrs=$A/work/addrs_dr.tsv > $E/pk_head_00441cb0.tsv 2>&1
timeout 900 python3 -I -B $A/tools/pk_all.py $O/head_00442da0.obj 00442da0 --leaf='?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z' --tsv --addrs=$A/work/addrs_dr.tsv > $E/pk_head_00442da0.tsv 2>&1
P=$A/work/pay_i2
python3 -I -B $A/tools/mkpair.py $P 00441cb0=$R/00441cb0.cpp 00442da0=$R/00442da0.cpp > $A/work/mkpair_i2.log 2>&1
STRICT=0 bash $A/tools/gradepair.sh $P $A/work/g_i2n 00441cb0 00442da0
bash $A/tools/gradepair.sh $P $A/work/g_i2s 00441cb0 00442da0
LANDVERIFY_STRICT_LEAF=1 STRICT=0 ROOTDIR=$A/work/root_new bash $A/tools/grade.sh $P/new $A/work/g_i2sl/new 00441cb0 00442da0
C=$A/work/cen_l2; mkdir -p $C
FABLE_ROOT=$A/work/root_head python3 -I -B $A/tools/census_cc.py $C $A/work/link2_set.txt > $A/work/cen_l2.out 2>&1
FABLE_ROOT=$A/work/root_new timeout 900 python3 -I -B $A/tools/ccl.py $A/work/plant/qai_plant.cpp $A/work/plant/qai_plant.obj > $A/work/plant/qai_plant.log 2>&1
L=$A/work/link2; mkdir -p $L; S2=""; for a in $(cat $A/work/link2_set.txt); do S2="$S2 $C/$a.obj"; done
timeout 900 python3 -I -B $A/tools/link_dups.py $L unit $S2 $O/head_00441cb0.obj $O/head_00442da0.obj -- $S2 $O/new_00441cb0.obj $O/new_00442da0.obj > $L/unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $L control $S2 $O/new_00441cb0.obj $O/new_00442da0.obj -- $S2 $O/new_00441cb0.obj $O/new_00442da0.obj $A/work/plant/qai_plant.obj > $L/control.txt 2>&1
echo JOBDONE > $A/work/job_i2.done
