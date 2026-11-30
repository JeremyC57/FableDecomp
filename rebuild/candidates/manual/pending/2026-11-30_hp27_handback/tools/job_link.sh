#!/usr/bin/env bash
# job_link.sh (HP26 item 2): definer link (RHP8-6). HEAD census objects of the callee definers 0x00436560 / 0x0082A1D0 / 0x0082A460 and the
# namer 0x0043B570 (obj_head), then link_dups HEAD set (+ HEAD unit objects) v new set (+ new unit objects), and the control (new set + a
# second copy of the new 0x00643DE5 object).
# Stated before the run (R504-8): the unit's only gained strong DEFs are its three PDB selves (objcmp2_*.txt), each defined once, so
# new duplicates = HEAD's, added 0; control = exactly +1 duplicate, ?ClearPrimitivesIfNecessary@CDrawMiniMap@NPlayerGui@@UAEXXZ.
W=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP27
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset FABLE_HDR_OVERLAY TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; R=rebuild/src/compiled
$W/tools/job_obj.sh $W/work/obj_cen - 00436560=$(ls $R/00/43/*00436560*.cpp) 0082a1d0=$(ls $R/00/82/*0082a1d0*.cpp) 0082a460=$(ls $R/00/82/*0082a460*.cpp)
O=$W/work/obj_cen; C="$O/00436560.obj $O/0082a1d0.obj $O/0082a460.obj $W/work/obj_head/0043b570.obj"
H="$W/work/obj_head/0064e83f.obj $W/work/obj_head/00643de5.obj $W/work/obj_head/00644660.obj"
N="$W/work/obj_new2/0064e83f.obj $W/work/obj_new2/00643de5.obj $W/work/obj_new2/00644660.obj"
L=$W/work/link; mkdir -p $L
timeout 900 python3 -I -B $W/tools/link_dups.py $L unit $C $H -- $C $N > $L/unit.txt 2>&1
timeout 900 python3 -I -B $W/tools/link_dups.py $L control $C $N -- $C $N $W/work/plant/plant_00643de5.obj > $L/control.txt 2>&1
echo JOBDONE > $W/work/link.done
