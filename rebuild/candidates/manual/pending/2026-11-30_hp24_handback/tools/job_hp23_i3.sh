#!/usr/bin/env bash
# job_hp23_i3.sh (HP23): item 3: pk_all --leaf HEAD (rec self) v new (row Leaf) for 0x00444ED0 / 0x00445390, pk_all on the scratch / control
# 0x0043B570 (rec self), vt7 on the four row objects, payloads and grades STRICT=0 / strict HEAD v new, strict leaf new. Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP24
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
O=$A/work/obj_i3; E=$A/evidence/i3/pk; mkdir -p $E; R=$A/rows/i3; AD=$A/work/addrs_i3.tsv
timeout 900 python3 -I -B $A/tools/pk_all.py $O/head_00444ed0.obj 00444ed0 --leaf='??1CDrawGuildSeal@NPlayerGui@@QAE@XZ' --tsv --addrs=$AD > $E/pk_head_00444ed0.tsv 2>&1
timeout 900 python3 -I -B $A/tools/pk_all.py $O/head_00445390.obj 00445390 --leaf='?VecDel@T@@QAEPAXI@Z' --tsv --addrs=$AD > $E/pk_head_00445390.tsv 2>&1
timeout 900 python3 -I -B $A/tools/pk_all.py $O/new_00444ed0.obj 00444ed0 --leaf='??1CDrawGuildSeal@NPlayerGui@@QAE@XZ' --tsv --addrs=$AD > $E/pk_new_00444ed0.tsv 2>&1
timeout 900 python3 -I -B $A/tools/pk_all.py $O/new_00445390.obj 00445390 --leaf='??_GCDrawGuildSeal@NPlayerGui@@QAEPAXI@Z' --tsv --addrs=$AD > $E/pk_new_00445390.tsv 2>&1
L='??0CPlayerGui@@QAE@ABVCMainGameComponent@@AAVCWorld@@AAVCGamePlayerInterface@@AAVCPlayerManager@@ABVCGraphicDataBank@@@Z'
timeout 900 python3 -I -B $A/tools/pk_all.py $O/scr_0043b570_gs.obj 0043b570 --leaf="$L" --tsv --addrs=$AD > $E/pk_scr_0043b570_gs.tsv 2>&1
timeout 900 python3 -I -B $A/tools/pk_all.py $O/ctl_0043b570.obj 0043b570 --leaf="$L" --tsv --addrs=$AD > $E/pk_ctl_0043b570.tsv 2>&1
python3 -I -B $A/tools/vt7.py $O/head_00444ed0.obj $O/head_00445390.obj $O/new_00444ed0.obj $O/new_00445390.obj > $A/evidence/i3/vt7.txt 2>&1
P=$A/work/pay_i3
python3 -I -B $A/tools/mkpair.py $P 00444ed0=$R/00444ed0.cpp 00445390=$R/00445390.cpp > $A/work/mkpair_i3.log 2>&1
STRICT=0 ROOTDIR=$A/work/root_head bash $A/tools/grade.sh $P/head $A/work/g_i3n/head 00444ed0 00445390
STRICT=0 ROOTDIR=$A/work/root_new3 bash $A/tools/grade.sh $P/new $A/work/g_i3n/new 00444ed0 00445390
ROOTDIR=$A/work/root_head bash $A/tools/grade.sh $P/head $A/work/g_i3s/head 00444ed0 00445390
ROOTDIR=$A/work/root_new3 bash $A/tools/grade.sh $P/new $A/work/g_i3s/new 00444ed0 00445390
LANDVERIFY_STRICT_LEAF=1 STRICT=0 ROOTDIR=$A/work/root_new3 bash $A/tools/grade.sh $P/new $A/work/g_i3sl/new 00444ed0 00445390
echo JOBDONE > $A/work/job_i3.done
