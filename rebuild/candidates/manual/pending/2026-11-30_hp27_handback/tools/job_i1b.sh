#!/usr/bin/env bash
# job_i1b.sh: item 1 definer link (RHP8-6) and re-witness compiles. Stated before the run (R504-8): the unit gains no strong DEF (objcmp:
# only two pick-any copies), its two new UNDs are defined by the census objects 0x0043FCF0 / 0x00A01C10, so new duplicates = HEAD's
# (added 0) and new non-CRT unresolved = HEAD's (added 0); the control (new set + a second copy of the new 0x0043B570 object) adds exactly
# 2 duplicates, ??0CPlayerGui@@...@Z and ?PeekGuiDef@CPlayerGui@@SIABVCPlayerGuiDef@@XZ (its only strong externals).
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP27
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset FABLE_HDR_OVERLAY TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
O=$A/work/obj_h1; C="$O/0043fcf0.obj $O/00a01c10.obj $O/00442d50.obj $O/00442e60.obj $O/00443840.obj $O/00443930.obj"
L=$A/work/link; mkdir -p $L $A/work/plant; cp $A/work/obj_n1/0043b570.obj $A/work/plant/plant_0043b570.obj
timeout 900 python3 -I -B $A/tools/link_dups.py $L unit $C $O/0043b570.obj -- $C $A/work/obj_n1/0043b570.obj > $L/unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $L control $C $A/work/obj_n1/0043b570.obj -- $C $A/work/obj_n1/0043b570.obj $A/work/plant/plant_0043b570.obj > $L/control.txt 2>&1
L='??0CPlayerGui@@QAE@ABVCMainGameComponent@@AAVCWorld@@AAVCGamePlayerInterface@@AAVCPlayerManager@@ABVCGraphicDataBank@@@Z'
$A/tools/job_gsrc.sh i1h 0043b570 /home/user/FableDecomp/rebuild/src/compiled/00/43/CPlayerGui_CPlayerGui_0043b570.cpp "$L"
$A/tools/job_gsrc.sh i1n 0043b570 $A/rows/i1/0043b570.cpp "$L" $A/HEADERS/rebuild/include
STRICT=0 ROOTDIR=$A/work/root_new bash $A/tools/grade.sh $A/work/pay_i1/new $A/work/g_i1/new_ns 0043b570
echo JOBDONE > $A/work/i1b.done
