#!/usr/bin/env bash
# job_i23.sh: items 2 / 3 (CFadeInFadeOutBase inline-ctor opt-in + 0x0082A460; CTemporaryBuffer virtual dtor + 0x00BE8920), sequential:
# include mirrors (new = repo + HEADERS; tok = + a token per HEADERS file), root_new, grade_src HEAD / new, objects HEAD / new (+ the
# 0x00436560 HEAD object), payloads + strict vland HEAD v new, hclosure + equiv real / token.
B=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP30
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset FABLE_HDR_OVERLAY TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; W=$B/work; R=rebuild/src/compiled
OV=$B/HEADERS/rebuild/include
python3 -I -B $B/tools/mkinc.py $W/inc_new $OV > $W/mkinc_new.log 2>&1
python3 -I -B $B/tools/mkinc.py $W/inc_tok $OV tok > $W/mkinc_tok.log 2>&1
INC=new bash $B/tools/mkroot.sh new >> $W/mkroot.log 2>&1
H2=$R/00/82/CMiniMapDisplay_CMiniMapDisplay_0082a460.cpp; H3=$R/00/be/CLandscapeBackgroundPatch_LoadCompressed_00be8920.cpp
L3='?LoadCompressed@CLandscapeBackgroundPatch@@QAE_NAAVCMemoryDataInputStream@@MM@Z'
bash $B/tools/job_gsrc.sh i23n 0082a460 $B/rows/i2/0082a460.cpp '??0CMiniMapDisplay@@QAE@XZ' $OV
bash $B/tools/job_gsrc.sh i23h 0082a460 $H2 '??0CMiniMapDisplay@@QAE@XZ'
bash $B/tools/job_gsrc.sh i23n 00be8920 $B/rows/i3/00be8920.cpp "$L3" $OV
bash $B/tools/job_gsrc.sh i23h 00be8920 $H3 "$L3"
$B/tools/job_obj.sh $W/obj_i23n $OV 0082a460=$B/rows/i2/0082a460.cpp 00be8920=$B/rows/i3/00be8920.cpp
$B/tools/job_obj.sh $W/obj_i23h - 0082a460=$H2 00be8920=$H3 00436560=$R/00/43/CFadeInFadeOutBase_CFadeInFadeOutBase_00436560.cpp
timeout 900 python3 -I -B $B/tools/mkpair.py $W/pay_i23 0082a460=$B/rows/i2/0082a460.cpp 00be8920=$B/rows/i3/00be8920.cpp,$B/rows/i3/00be8920_test.cpp > $W/mkpair_i23.log 2>&1
ROOTDIR=$W/root_head bash $B/tools/grade.sh $W/pay_i23/head $W/g_i23/head 0082a460 00be8920
ROOTDIR=$W/root_new bash $B/tools/grade.sh $W/pay_i23/new $W/g_i23/new 0082a460 00be8920
python3 -I -B $B/tools/hclosure.py /home/user/FableDecomp/rebuild/include $W/clos_i23.txt engine/CFadeInFadeOutBase.h candidates/landscape_background_patch_compressed.h > $W/clos_i23.log 2>&1
E=$B/tools/equiv_check.py; mkdir -p $B/evidence/i23
timeout 900 python3 -I -B $E $W/inc_head $W/inc_new $B/evidence/i23/equiv_real.tsv $W/clos_i23.txt > $B/evidence/i23/equiv_real.log 2>&1
timeout 900 python3 -I -B $E $W/inc_head $W/inc_tok $B/evidence/i23/equiv_tok.tsv $W/clos_i23.txt > $B/evidence/i23/equiv_tok.log 2>&1
echo JOBDONE > $W/i23.done
