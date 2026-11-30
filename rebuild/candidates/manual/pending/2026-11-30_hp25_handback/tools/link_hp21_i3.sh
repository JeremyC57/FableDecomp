#!/usr/bin/env bash
# link_hp21_i3.sh (HP21 item 3): HEAD census objects (catalog flags, root_head) of every other landed text namer of CDrawPerceivers (18 rows),
# the stand-in DeleteData row 0x00443820, Reset 0x00444670, ~vector<CEnginePrimitiveHandle> 0x00440C40, the clear target row 0x0043F230 and the
# R508-2 control 0x0043A570; then the definer link: set + the 4 unit rows HEAD v new, and the control (new + work/plant/perc_plant.obj, one
# strong ??1CDrawPerceivers@NPlayerGui@@QAE@XZ).
# Stated before the run (R504-8): new duplicates = HEAD's tuples, added 0 (the symbols the unit objects gain are pick-any COMDATs; the strong DEF
# lost is the scaffolding ?DestroyDrawPerceivers@@YIXPAVCDrawPerceivers@NPlayerGui@@@Z; 0x004378F0 / 0x00437900 are object-identical); control
# exactly +1 (??1CDrawPerceivers). Unresolved: the one-argument clear spelling (HEAD) and the two-argument one (new) are both unresolved (no landed
# definer: 0x0043F230's self is the CListPolymorphicElement spelling), so no reference HEAD resolved is left unresolved.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP25
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
C=$A/work/cen_l3; mkdir -p $C; : > $A/work/link3_todo.txt
for a in $(cat $A/work/link3_set.txt); do if [ -f $A/work/cen_l2/$a.obj ]; then cp $A/work/cen_l2/$a.obj $C/$a.obj; else echo $a >> $A/work/link3_todo.txt; fi; done
FABLE_ROOT=$A/work/root_head python3 -I -B $A/tools/census_cc.py $C $A/work/link3_todo.txt > $A/work/cen_l3.out 2>&1
FABLE_ROOT=$A/work/root_new timeout 900 python3 -I -B $A/tools/ccl.py $A/work/plant/perc_plant.cpp $A/work/plant/perc_plant.obj > $A/work/plant/perc_plant.log 2>&1
O=$A/work/link3; mkdir -p $O; L=""; for a in $(cat $A/work/link3_set.txt); do L="$L $C/$a.obj"; done
H=""; N=""; for a in 00441c20 00442d30 004378f0 00437900; do H="$H $A/work/obj_i3/head_$a.obj"; N="$N $A/work/obj_i3/new_$a.obj"; done
timeout 900 python3 -I -B $A/tools/link_dups.py $O unit $L $H -- $L $N > $O/unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $O control $L $N -- $L $N $A/work/plant/perc_plant.obj > $O/control.txt 2>&1
echo JOBDONE > $A/work/link3.done
