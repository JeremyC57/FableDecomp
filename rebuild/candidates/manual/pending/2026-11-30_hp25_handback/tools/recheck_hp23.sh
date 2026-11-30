#!/usr/bin/env bash
# recheck_hp23.sh: after NF516 landed (coordinator message): fresh HEAD census objects of all three link sets (root_head; rebuild/include is
# still diff -rq equal to inc_head), fresh HEAD and new unit objects, the scratch / control 0x0043B570 pairs, re-pulled HEAD payloads and
# HEAD v new strict grades, pk_all --leaf on every unit object, scratch and control and HEAD 0x0043B570, and the three definer links
# (expected: as before NF516 -- added 0, control +1 each). Sequential, one job; outputs under work/rc/ and evidence/recheck/.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP25
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
W=$A/work/rc; E=$A/evidence/recheck; mkdir -p $W $E/pk
for i in 1 2 3; do FABLE_ROOT=$A/work/root_head python3 -I -B $A/tools/census_cc.py $W/cen_l$i $A/work/link${i}_set.txt > $W/cen_l$i.out 2>&1; done
O=$W/obj; mkdir -p $O
cc() { FABLE_ROOT=$1 timeout 900 python3 -I -B $A/tools/ccl.py $2 $3 > $3.log 2>&1; }
cc $A/work/root_head rebuild/src/compiled/00/8e/CTCPhysicsStandard_PerformForceUpdates_008e5f00.cpp $O/head_008e5f00.obj
cc $A/work/root_head rebuild/src/compiled/00/8e/CThing_AddToRenderList_008e5fb0.cpp $O/head_008e5fb0.obj
cc $A/work/root_head rebuild/src/compiled/00/44/CPrimitiveHandleSet00441ee0_CPrimitiveHandleSet00441ee0_00441ee0.cpp $O/head_00441ee0.obj
cc $A/work/root_head rebuild/src/compiled/00/44/CLandscapeBackgroundPatch_vectordeletingdestructor_00442f00.cpp $O/head_00442f00.obj
cc $A/work/root_head rebuild/src/compiled/00/44/NPlayerGuiCDrawGuildSeal_CDrawGuildSeal_00444ed0.cpp $O/head_00444ed0.obj
cc $A/work/root_head rebuild/src/compiled/00/44/CLandscapeBackgroundPatch_vectordeletingdestructor_00445390.cpp $O/head_00445390.obj
for a in 008e5f00 008e5fb0; do cc $A/work/root_new $A/rows/i1/$a.cpp $O/new_$a.obj; done
for a in 00441ee0 00442f00; do cc $A/work/root_new2 $A/rows/i2/$a.cpp $O/new_$a.obj; done
for a in 00444ed0 00445390; do cc $A/work/root_new3 $A/rows/i3/$a.cpp $O/new_$a.obj; done
cc $A/work/root_gate2 $A/rows/i2/0043b570_ab.cpp $O/scr_ab.obj; cc $A/work/root_gate2 $A/rows/i2/0043b570_ctl.cpp $O/ctl_ab.obj
cc $A/work/root_gate3 $A/rows/i3/0043b570_gs.cpp $O/scr_gs.obj; cc $A/work/root_gate3 $A/rows/i2/0043b570_ab.cpp $O/ctl_gs.obj
pk() { timeout 900 python3 -I -B $A/tools/pk_all.py $1 $2 --leaf="$3" --tsv --addrs=$4 > $5 2>&1; }
pk $O/head_008e5f00.obj 008e5f00 '?PerformForceUpdates@CTCPhysicsStandard@@QAEXXZ' $A/work/addrs_i1.tsv $E/pk/head_008e5f00.tsv
pk $O/head_008e5fb0.obj 008e5fb0 '?AddToRenderList@CThing@@QAEXXZ' $A/work/addrs_i1.tsv $E/pk/head_008e5fb0.tsv
pk $O/new_008e5f00.obj 008e5f00 '?ApplyGravitationalForces@CTCPhysicsStandard@@IAEXXZ' $A/work/addrs_i1.tsv $E/pk/new_008e5f00.tsv
pk $O/new_008e5fb0.obj 008e5fb0 '?ApplyEnvironmentalForces@CTCPhysicsStandard@@IAEXXZ' $A/work/addrs_i1.tsv $E/pk/new_008e5fb0.tsv
pk $O/head_00441ee0.obj 00441ee0 '??1CPrimitiveHandleSet_00441ee0@@QAE@XZ' $A/work/addrs_i2.tsv $E/pk/head_00441ee0.tsv
pk $O/head_00442f00.obj 00442f00 '?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z' $A/work/addrs_i2.tsv $E/pk/head_00442f00.tsv
pk $O/new_00441ee0.obj 00441ee0 '??1CDrawAbilityButtons@NPlayerGui@@QAE@XZ' $A/work/addrs_i2.tsv $E/pk/new_00441ee0.tsv
pk $O/new_00442f00.obj 00442f00 '??_GCDrawAbilityButtons@NPlayerGui@@QAEPAXI@Z' $A/work/addrs_i2.tsv $E/pk/new_00442f00.tsv
pk $O/head_00444ed0.obj 00444ed0 '??1CDrawGuildSeal@NPlayerGui@@QAE@XZ' $A/work/addrs_i3.tsv $E/pk/head_00444ed0.tsv
pk $O/head_00445390.obj 00445390 '?VecDel@T@@QAEPAXI@Z' $A/work/addrs_i3.tsv $E/pk/head_00445390.tsv
pk $O/new_00444ed0.obj 00444ed0 '??1CDrawGuildSeal@NPlayerGui@@QAE@XZ' $A/work/addrs_i3.tsv $E/pk/new_00444ed0.tsv
pk $O/new_00445390.obj 00445390 '??_GCDrawGuildSeal@NPlayerGui@@QAEPAXI@Z' $A/work/addrs_i3.tsv $E/pk/new_00445390.tsv
L='??0CPlayerGui@@QAE@ABVCMainGameComponent@@AAVCWorld@@AAVCGamePlayerInterface@@AAVCPlayerManager@@ABVCGraphicDataBank@@@Z'
pk $W/cen_l2/0043b570.obj 0043b570 "$L" $A/work/addrs_i3.tsv $E/pk/head_0043b570.tsv
for x in scr_ab ctl_ab scr_gs ctl_gs; do pk $O/$x.obj 0043b570 "$L" $A/work/addrs_i3.tsv $E/pk/$x.tsv; done
P=$W/pay; python3 -I -B $A/tools/mkpair.py $P 008e5f00=$A/rows/i1/008e5f00.cpp 008e5fb0=$A/rows/i1/008e5fb0.cpp 00441ee0=$A/rows/i2/00441ee0.cpp 00442f00=$A/rows/i2/00442f00.cpp 00444ed0=$A/rows/i3/00444ed0.cpp 00445390=$A/rows/i3/00445390.cpp > $W/mkpair.log 2>&1
ROOTDIR=$A/work/root_head bash $A/tools/grade.sh $P/head $W/g_s/head 008e5f00 008e5fb0 00441ee0 00442f00 00444ed0 00445390
ROOTDIR=$A/work/root_new bash $A/tools/grade.sh $P/new $W/g_s/new 008e5f00 008e5fb0
ROOTDIR=$A/work/root_new2 bash $A/tools/grade.sh $P/new $W/g_s/new 00441ee0 00442f00
ROOTDIR=$A/work/root_new3 bash $A/tools/grade.sh $P/new $W/g_s/new 00444ed0 00445390
lk() { i=$1; shift; S2=""; for a in $(cat $A/work/link${i}_set.txt); do S2="$S2 $W/cen_l$i/$a.obj"; done; mkdir -p $W/link$i
  timeout 900 python3 -I -B $A/tools/link_dups.py $W/link$i unit $S2 $O/head_$1.obj $O/head_$2.obj -- $S2 $O/new_$1.obj $O/new_$2.obj > $W/link$i/unit.txt 2>&1
  timeout 900 python3 -I -B $A/tools/link_dups.py $W/link$i control $S2 $O/new_$1.obj $O/new_$2.obj -- $S2 $O/new_$1.obj $O/new_$2.obj $3 > $W/link$i/control.txt 2>&1; }
lk 1 008e5f00 008e5fb0 $A/work/plant1/agf_plant.obj
lk 2 00441ee0 00442f00 $A/work/plant/ab_plant.obj
lk 3 00444ed0 00445390 $A/work/plant/gs_plant.obj
echo JOBDONE > $A/work/recheck.done
