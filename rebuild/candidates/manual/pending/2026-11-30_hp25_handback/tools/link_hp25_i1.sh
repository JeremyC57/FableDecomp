#!/usr/bin/env bash
# link_hp25_i1.sh (HP25 item 1): definer link (RHP8-6). Set = the 142 other CDrawQuestInfo text namers (HEAD census objects, cen1) + 0x0042AB73
# (definer of ~_List_base<long>, RHP23-2), 0x00441140 (clear), 0x00440C40 (~vector<CEnginePrimitiveHandle>), 0x00445370 (DeleteData), 0x00445470 (Reset).
# No landed row's Leaf / self is a gained name other than 0x00443D70's own (evidence/i1/gained_names.tsv).
# Stated before the run (R504-8): new duplicates = HEAD's minus any that name ?DestroyDrawQuestInfo@@YIXPAVCDrawQuestInfo@NPlayerGui@@@Z or
# ?VecDel@T@@QAEPAXI@Z (the two strong stand-ins the unit drops), added 0. Control = the new set + qi_plant.obj (one strong
# ??1CDrawQuestInfo@NPlayerGui@@QAE@XZ): exactly +1 duplicate over the new set, that symbol (v a pick-any copy).
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP25
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
P=$A/work/plant; FABLE_ROOT=$A/work/root_head timeout 900 python3 -I -B $A/tools/ccl.py $P/qi_plant.cpp $P/qi_plant.obj > $P/qi_plant.log 2>&1
C=$A/work/cen1; O=$A/work/obj_i1; L=$A/work/link1; mkdir -p $L; S2=""; for a in $(cat $A/work/link1_set.txt); do S2="$S2 $C/$a.obj"; done
timeout 900 python3 -I -B $A/tools/link_dups.py $L unit $S2 $O/head_00443d70.obj $O/head_00444eb0.obj -- $S2 $O/new_00443d70.obj $O/new_00444eb0.obj > $L/unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $L control $S2 $O/new_00443d70.obj $O/new_00444eb0.obj -- $S2 $O/new_00443d70.obj $O/new_00444eb0.obj $P/qi_plant.obj > $L/control.txt 2>&1
echo JOBDONE > $A/work/link1.done
