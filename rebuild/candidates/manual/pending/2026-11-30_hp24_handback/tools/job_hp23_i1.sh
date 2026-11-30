#!/usr/bin/env bash
# job_hp23_i1.sh (HP23): item 1: pk_all --leaf HEAD (rec self) v new (row Leaf) for 0x008E5F00 / 0x008E5FB0, vt7 on all four objects,
# payloads and grades STRICT=0 / strict HEAD v new, strict leaf new. Sequential, one job.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP24
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
O=$A/work/obj_i1; E=$A/evidence/i1/pk; mkdir -p $E; R=$A/rows/i1
timeout 900 python3 -I -B $A/tools/pk_all.py $O/head_008e5f00.obj 008e5f00 --leaf='?PerformForceUpdates@CTCPhysicsStandard@@QAEXXZ' --tsv > $E/pk_head_008e5f00.tsv 2>&1
timeout 900 python3 -I -B $A/tools/pk_all.py $O/head_008e5fb0.obj 008e5fb0 --leaf='?AddToRenderList@CThing@@QAEXXZ' --tsv > $E/pk_head_008e5fb0.tsv 2>&1
timeout 900 python3 -I -B $A/tools/pk_all.py $O/new_008e5f00.obj 008e5f00 --leaf='?ApplyGravitationalForces@CTCPhysicsStandard@@IAEXXZ' --tsv --addrs=$A/work/addrs_i1.tsv > $E/pk_new_008e5f00.tsv 2>&1
timeout 900 python3 -I -B $A/tools/pk_all.py $O/new_008e5fb0.obj 008e5fb0 --leaf='?ApplyEnvironmentalForces@CTCPhysicsStandard@@IAEXXZ' --tsv --addrs=$A/work/addrs_i1.tsv > $E/pk_new_008e5fb0.tsv 2>&1
python3 -I -B $A/tools/vt7.py $O/head_008e5f00.obj $O/head_008e5fb0.obj $O/new_008e5f00.obj $O/new_008e5fb0.obj > $A/evidence/i1/vt7.txt 2>&1
P=$A/work/pay_i1
python3 -I -B $A/tools/mkpair.py $P 008e5f00=$R/008e5f00.cpp 008e5fb0=$R/008e5fb0.cpp > $A/work/mkpair_i1.log 2>&1
STRICT=0 bash $A/tools/gradepair.sh $P $A/work/g_i1n 008e5f00 008e5fb0
bash $A/tools/gradepair.sh $P $A/work/g_i1s 008e5f00 008e5fb0
LANDVERIFY_STRICT_LEAF=1 STRICT=0 ROOTDIR=$A/work/root_new bash $A/tools/grade.sh $P/new $A/work/g_i1sl/new 008e5f00 008e5fb0
echo JOBDONE > $A/work/job_i1.done
