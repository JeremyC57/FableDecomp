#!/usr/bin/env bash
# job_hp23_i2.sh (HP23): item 2: pk_all --leaf HEAD (rec self) v new (row Leaf) for 0x00441EE0 / 0x00442F00, pk_all on the scratch / control
# 0x0043B570 (rec self), vt7 on the four row objects, payloads and grades STRICT=0 / strict HEAD v new, strict leaf new. Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP23
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
O=$A/work/obj_i2; E=$A/evidence/i2/pk; mkdir -p $E; R=$A/rows/i2; AD=$A/work/addrs_i2.tsv
timeout 900 python3 -I -B $A/tools/pk_all.py $O/head_00441ee0.obj 00441ee0 --leaf='??1CPrimitiveHandleSet_00441ee0@@QAE@XZ' --tsv --addrs=$AD > $E/pk_head_00441ee0.tsv 2>&1
timeout 900 python3 -I -B $A/tools/pk_all.py $O/head_00442f00.obj 00442f00 --leaf='?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z' --tsv --addrs=$AD > $E/pk_head_00442f00.tsv 2>&1
timeout 900 python3 -I -B $A/tools/pk_all.py $O/new_00441ee0.obj 00441ee0 --leaf='??1CDrawAbilityButtons@NPlayerGui@@QAE@XZ' --tsv --addrs=$AD > $E/pk_new_00441ee0.tsv 2>&1
timeout 900 python3 -I -B $A/tools/pk_all.py $O/new_00442f00.obj 00442f00 --leaf='??_GCDrawAbilityButtons@NPlayerGui@@QAEPAXI@Z' --tsv --addrs=$AD > $E/pk_new_00442f00.tsv 2>&1
L='??0CPlayerGui@@QAE@ABVCMainGameComponent@@AAVCWorld@@AAVCGamePlayerInterface@@AAVCPlayerManager@@ABVCGraphicDataBank@@@Z'
timeout 900 python3 -I -B $A/tools/pk_all.py $O/scr_0043b570_ab.obj 0043b570 --leaf="$L" --tsv --addrs=$AD > $E/pk_scr_0043b570_ab.tsv 2>&1
timeout 900 python3 -I -B $A/tools/pk_all.py $O/ctl_0043b570.obj 0043b570 --leaf="$L" --tsv --addrs=$AD > $E/pk_ctl_0043b570.tsv 2>&1
python3 -I -B $A/tools/vt7.py $O/head_00441ee0.obj $O/head_00442f00.obj $O/new_00441ee0.obj $O/new_00442f00.obj > $A/evidence/i2/vt7.txt 2>&1
P=$A/work/pay_i2
python3 -I -B $A/tools/mkpair.py $P 00441ee0=$R/00441ee0.cpp 00442f00=$R/00442f00.cpp > $A/work/mkpair_i2.log 2>&1
STRICT=0 ROOTDIR=$A/work/root_head bash $A/tools/grade.sh $P/head $A/work/g_i2n/head 00441ee0 00442f00
STRICT=0 ROOTDIR=$A/work/root_new2 bash $A/tools/grade.sh $P/new $A/work/g_i2n/new 00441ee0 00442f00
ROOTDIR=$A/work/root_head bash $A/tools/grade.sh $P/head $A/work/g_i2s/head 00441ee0 00442f00
ROOTDIR=$A/work/root_new2 bash $A/tools/grade.sh $P/new $A/work/g_i2s/new 00441ee0 00442f00
LANDVERIFY_STRICT_LEAF=1 STRICT=0 ROOTDIR=$A/work/root_new2 bash $A/tools/grade.sh $P/new $A/work/g_i2sl/new 00441ee0 00442f00
echo JOBDONE > $A/work/job_i2.done
