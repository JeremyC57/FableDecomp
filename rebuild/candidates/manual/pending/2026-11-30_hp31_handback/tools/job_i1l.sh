#!/usr/bin/env bash
# job_i1l.sh: item 1 definer link (RHP8-6). HEAD census objects of the callee / slot definers and the namer 0x0043B570, then link_dups
# HEAD set (+ HEAD unit objects) v new set (+ new unit objects), and the control (new set + a second copy of the new 0x0064F659 object).
# Stated before the run (R504-8): the unit's only gained strong DEFs are its two selves (objcmp: the PDB ctor; 0x00655B33's _List_base
# ctor is a pick-any explicit instantiation), so new duplicates = HEAD's, added 0; control = exactly +1 duplicate,
# ??0CDrawQuestInfo@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@...@Z. Unresolved (non-CRT), new v HEAD: leave ?v00@CDrawQuestInfo,
# ??0CRetailElementList, ??0CDrawBase@..PAX; gain ??0CDrawBase@..AAV (table-bound at 0x0064CC65, whose self is a stand-in: the HP26 / K1
# gap) and ??1?$_List_base<CCountedPointer<CQuestInfoElement>> (no landed definer: the RULINGS_NEEDED HR1 item).
B=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP31
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset FABLE_HDR_OVERLAY TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; R=rebuild/src/compiled
O=$B/work/obj_cen1
$B/tools/job_obj.sh $O - 0043b570=$R/00/43/CPlayerGui_CPlayerGui_0043b570.cpp 00644d0e=$R/00/64/NPlayerGuiCDrawQuestInfo_ClearPrimitivesIfNecessary_00644d0e.cpp 0064cc65=$R/00/64/NPlayerGuiCDrawBase_CDrawBase_0064cc65.cpp 0042ab58=$R/00/42/stdListbaselongstdallocatorlong_Listbase_0042ab58.cpp 0042ab73=$R/00/42/stdListbaselongstdallocatorlong_Listbase_0042ab73.cpp 0099aed0=$R/00/99/CWideString_CWideString_0099aed0.cpp 00443f90=$R/00/44/stdvector_resize_00443f90.cpp 00440d70=$R/00/44/stdvector_erase_00440d70.cpp 00442760=$R/00/44/NPlayerGuiCDrawBase_ClearPrimitives_00442760.cpp
C="$O/0043b570.obj $O/00644d0e.obj $O/0064cc65.obj $O/0042ab58.obj $O/0042ab73.obj $O/0099aed0.obj $O/00443f90.obj $O/00440d70.obj $O/00442760.obj"
H="$B/work/obj_h1/0064f659.obj $B/work/obj_h1/00655b33.obj"; N="$B/work/obj_n1/0064f659.obj $B/work/obj_n1/00655b33.obj"
L=$B/work/link1; mkdir -p $L $B/work/plant; cp $B/work/obj_n1/0064f659.obj $B/work/plant/plant_0064f659.obj
timeout 900 python3 -I -B $B/tools/link_dups.py $L unit $C $H -- $C $N > $L/unit.txt 2>&1
timeout 900 python3 -I -B $B/tools/link_dups.py $L control $C $N -- $C $N $B/work/plant/plant_0064f659.obj > $L/control.txt 2>&1
echo JOBDONE > $B/work/i1l.done
