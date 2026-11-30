#!/usr/bin/env bash
# job_i3g.sh: item 3 gates, sequential: payloads, strict vland HEAD v new (both root_head: item 3 edits no header), HEAD census objects of the
# callee / slot definers, definer link HEAD v new + control.
# Link expectation (stated first, R504-8): the unit's only strong DEF changes are its selves (objcmp: the two PDB ctors; 0x00655B18's
# explicit instantiation is pick-any), so duplicates new = HEAD, added 0; unresolved: the PDB ctors that 0x0043B570 references GONE,
# ??0CRetailList_node0x14 / ??0CIntelligentPointer_CThing / ?v00 / ??0CDrawBase@@..PAX / ??0CDrawBase@NPlayerGui@@..PAX GONE, no new one
# (??0?$CIntelligentPointer<CThing> = 0x004A96F0, ??1CBaseIntelligentPointer = 0x00A01C10, ??1?$_List_base<SDamageValue> = 0x0043FCF0, all
# defined in the set; ??0CDrawBase@..AAV already unresolved through 0x0043B570); control (+ a second copy of the new 0x006542A4 object) adds
# exactly 1 duplicate, ??0CDrawHighlightingTargetingCursor@NPlayerGui@@QAE@AAV...@Z.
B=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP31
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset FABLE_HDR_OVERLAY TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; W=$B/work; R=rebuild/src/compiled
timeout 900 python3 -I -B $B/tools/mkpair.py $W/pay_i3 0064d3da=$B/rows/i3/0064d3da.cpp 006542a4=$B/rows/i3/006542a4.cpp 00655b18=$B/rows/i3/00655b18.cpp > $W/mkpair_i3.log 2>&1
ROOTDIR=$W/root_head bash $B/tools/grade.sh $W/pay_i3/head $W/g_i3/head 0064d3da 006542a4 00655b18
ROOTDIR=$W/root_head bash $B/tools/grade.sh $W/pay_i3/new $W/g_i3/new 0064d3da 006542a4 00655b18
O=$W/obj_cen3
$B/tools/job_obj.sh $O - 0043b570=$R/00/43/CPlayerGui_CPlayerGui_0043b570.cpp 0064cc65=$R/00/64/NPlayerGuiCDrawBase_CDrawBase_0064cc65.cpp 0043fcf0=$R/00/43/stdListbase_Listbase_0043fcf0.cpp 00a01c10=$R/00/a0/CBaseIntelligentPointer_CBaseIntelligentPointer_00a01c10.cpp 004a96f0=$R/00/4a/CIntelligentPointer_CThing_CIntelligentPointer_004a96f0.cpp 00443f90=$R/00/44/stdvector_resize_00443f90.cpp 00644627=$R/00/64/NPlayerGuiCDrawBase_ClearPrimitivesIfNecessary_00644627.cpp 00442760=$R/00/44/NPlayerGuiCDrawBase_ClearPrimitives_00442760.cpp
C="$O/0043b570.obj $O/0064cc65.obj $O/0043fcf0.obj $O/00a01c10.obj $O/004a96f0.obj $O/00443f90.obj $O/00644627.obj $O/00442760.obj"
H="$W/obj_h3/0064d3da.obj $W/obj_h3/006542a4.obj $W/obj_h3/00655b18.obj"; N="$W/obj_n3/0064d3da.obj $W/obj_n3/006542a4.obj $W/obj_n3/00655b18.obj"
L=$W/link3; mkdir -p $L; cp $W/obj_n3/006542a4.obj $W/plant/plant_006542a4.obj
timeout 900 python3 -I -B $B/tools/link_dups.py $L unit $C $H -- $C $N > $L/unit.txt 2>&1
timeout 900 python3 -I -B $B/tools/link_dups.py $L control $C $N -- $C $N $W/plant/plant_006542a4.obj > $L/control.txt 2>&1
echo JOBDONE > $W/i3g.done
