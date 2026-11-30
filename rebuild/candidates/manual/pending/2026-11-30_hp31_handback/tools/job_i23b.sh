#!/usr/bin/env bash
# job_i23b.sh: after pin_asserts on the landscape header: mirrors new2 / tok2, root_new2, regrade + objects of both rows on new2, strict vland
# new, equiv real / token over the same closure (clos_i23.txt), then the definer link for items 2 / 3.
# Link expectation (stated before the run, R504-8): 0x0082A460 HEAD and new define the same set (objcmp: no DEF change; the
# ??0CFadeInFadeOutBase@@QAE@XZ copy is pick-any in both); 0x00BE8920 defines only its strong self both sides. Set = HEAD 0x00436560 object
# + the two rows: duplicates HEAD 1 (??0CFadeInFadeOutBase@@QAE@XZ: 0x00436560 strong v 0x0082A460 pick-any, the R522-5 debt) -> new 1, added 0.
# Control (+ a second copy of the new 0x00BE8920 object): exactly 1 added, ?LoadCompressed@CLandscapeBackgroundPatch@@QAE_NAAVCMemoryDataInputStream@@MM@Z.
B=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP31
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset FABLE_HDR_OVERLAY TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; W=$B/work
OV=$B/HEADERS/rebuild/include
python3 -I -B $B/tools/mkinc.py $W/inc_new2 $OV > $W/mkinc_new2.log 2>&1
python3 -I -B $B/tools/mkinc.py $W/inc_tok2 $OV tok > $W/mkinc_tok2.log 2>&1
INC=new2 bash $B/tools/mkroot.sh new2 >> $W/mkroot.log 2>&1
L3='?LoadCompressed@CLandscapeBackgroundPatch@@QAE_NAAVCMemoryDataInputStream@@MM@Z'
bash $B/tools/job_gsrc.sh i23n2 0082a460 $B/rows/i2/0082a460.cpp '??0CMiniMapDisplay@@QAE@XZ' $OV
bash $B/tools/job_gsrc.sh i23n2 00be8920 $B/rows/i3/00be8920.cpp "$L3" $OV
$B/tools/job_obj.sh $W/obj_i23n2 $OV 0082a460=$B/rows/i2/0082a460.cpp 00be8920=$B/rows/i3/00be8920.cpp
ROOTDIR=$W/root_new2 bash $B/tools/grade.sh $W/pay_i23/new $W/g_i23/new2 0082a460 00be8920
STRICT=0 ROOTDIR=$W/root_new2 bash $B/tools/grade.sh $W/pay_i23/new $W/g_i23/new2_ns 0082a460 00be8920
E=$B/tools/equiv_check.py
timeout 900 python3 -I -B $E $W/inc_head $W/inc_new2 $B/evidence/i23/equiv_real2.tsv $W/clos_i23.txt > $B/evidence/i23/equiv_real2.log 2>&1
timeout 900 python3 -I -B $E $W/inc_head $W/inc_tok2 $B/evidence/i23/equiv_tok2.tsv $W/clos_i23.txt > $B/evidence/i23/equiv_tok2.log 2>&1
L=$W/link_i23; mkdir -p $L $W/plant; cp $W/obj_i23n2/00be8920.obj $W/plant/plant_00be8920.obj
C=$W/obj_i23h/00436560.obj
timeout 900 python3 -I -B $B/tools/link_dups.py $L unit $C $W/obj_i23h/0082a460.obj $W/obj_i23h/00be8920.obj -- $C $W/obj_i23n2/0082a460.obj $W/obj_i23n2/00be8920.obj > $L/unit.txt 2>&1
timeout 900 python3 -I -B $B/tools/link_dups.py $L control $C $W/obj_i23n2/0082a460.obj $W/obj_i23n2/00be8920.obj -- $C $W/obj_i23n2/0082a460.obj $W/obj_i23n2/00be8920.obj $W/plant/plant_00be8920.obj > $L/control.txt 2>&1
echo JOBDONE > $W/i23b.done
