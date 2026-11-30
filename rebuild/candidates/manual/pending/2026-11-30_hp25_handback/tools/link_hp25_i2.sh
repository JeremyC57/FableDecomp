#!/usr/bin/env bash
# link_hp25_i2.sh (HP25 item 2, with item 1): definer link (RHP8-6). Set = item 1's set (the CDrawQuestInfo text namers + 0x0042AB73 / 0x00441140 /
# 0x00440C40 / 0x00445370 / 0x00445470), the 13 CDrawNPCName text namers, the drawer-family ??1 / ??_G / DeleteData rows of work/addrs.tsv,
# 0x00442610 (~CMiniMapDisplay), 0x004432B0 (the deque dtor), 0x004406D0 and 0x009D83E0 (landed rows whose Leaf is a name the new
# 0x0043B570 object gains); HEAD census objects (cen1 / cen2). HEAD side: + HEAD 0x0043B570 / 0x00443D70 / 0x00444EB0; new side: + the new three.
# Stated before the run (R504-8): every name the new 0x0043B570 gains is a pick-any COMDAT (objcmp: no strong DEF gained), so new duplicates =
# HEAD's minus any that name ?DestroyDrawQuestInfo@@YIXPAVCDrawQuestInfo@NPlayerGui@@@Z or ?VecDel@T@@QAEPAXI@Z, added 0. Control = the new set +
# qi_plant.obj (one strong ??1CDrawQuestInfo@NPlayerGui@@QAE@XZ): exactly +1 duplicate over the new set, that symbol.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP25
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
L=$A/work/link2; mkdir -p $L; S2=""; for a in $(cat $A/work/link2_set_all.txt); do if [ -f $A/work/cen1/$a.obj ]; then S2="$S2 $A/work/cen1/$a.obj"; else S2="$S2 $A/work/cen2/$a.obj"; fi; done
H="$A/work/obj_i2/head_0043b570.obj $A/work/obj_i1/head_00443d70.obj $A/work/obj_i1/head_00444eb0.obj"
N="$A/work/obj_i2/new_0043b570.obj $A/work/obj_i1/new_00443d70.obj $A/work/obj_i1/new_00444eb0.obj"
timeout 900 python3 -I -B $A/tools/link_dups.py $L unit $S2 $H -- $S2 $N > $L/unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $L control $S2 $N -- $S2 $N $A/work/plant/qi_plant.obj > $L/control.txt 2>&1
echo JOBDONE > $A/work/link2.done
