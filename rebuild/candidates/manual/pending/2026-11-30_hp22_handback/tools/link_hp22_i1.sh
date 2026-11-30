#!/usr/bin/env bash
# link_hp22_i1.sh (HP22 item 1): HEAD census objects (catalog flags, root_head) of every other landed text namer of CDraw2DText (13 rows), the
# ~vector<CEnginePrimitiveHandle> row 0x00440C40 (a Leaf the unit objects gain), the clear target 0x00440770, the base slot 0x00644627 and its
# other binder 0x00644D0E, Reset<CDraw2DText> 0x00445120 (stores 0x00444D70); then the definer link: set + the 4 unit rows HEAD v new, and the
# control (new + work/plant/t2d_plant.obj, one strong ??1CDraw2DText@NPlayerGui@@QAE@XZ).
# Stated before the run (R504-8): new duplicates = HEAD's tuples, added 0. The DEFs the unit objects gain are pick-any COMDATs (??1 / ??_G /
# DeleteData CDraw2DText, ??1CDrawBase, the vector / list internals) plus one strong ?ClearPrimitivesIfNecessary@CDraw2DText@NPlayerGui@@UAEXXZ
# (0x00646567's new self; no other landed text defines it); the strong DEFs lost are the four stand-in selves. Control: exactly +1, ??1CDraw2DText
# (the plant's strong copy against the unit's / 0x0043B570's pick-any ones).
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP22
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
C=$A/work/cen_l1; mkdir -p $C
FABLE_ROOT=$A/work/root_head python3 -I -B $A/tools/census_cc.py $C $A/work/link1_set.txt > $A/work/cen_l1.out 2>&1
FABLE_ROOT=$A/work/root_new timeout 900 python3 -I -B $A/tools/ccl.py $A/work/plant/t2d_plant.cpp $A/work/plant/t2d_plant.obj > $A/work/plant/t2d_plant.log 2>&1
O=$A/work/link1; mkdir -p $O; L=""; for a in $(cat $A/work/link1_set.txt); do L="$L $C/$a.obj"; done
H=""; N=""; for a in 00443140 00443bb0 00444d70 00646567; do H="$H $A/work/obj_i1/head_$a.obj"; N="$N $A/work/obj_i1/new_$a.obj"; done
timeout 900 python3 -I -B $A/tools/link_dups.py $O unit $L $H -- $L $N > $O/unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $O control $L $N -- $L $N $A/work/plant/t2d_plant.obj > $O/control.txt 2>&1
echo JOBDONE > $A/work/link1.done
