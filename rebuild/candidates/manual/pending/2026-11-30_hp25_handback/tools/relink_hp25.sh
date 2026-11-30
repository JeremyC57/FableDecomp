#!/usr/bin/env bash
# relink_hp25.sh (HP25, after NF518 landed at 339f7b9c94): HEAD census objects (root_head = rebuild/include unchanged + live HEAD sources) of
# NF518's eight rows (cen3), then both definer links again with those objects replacing the pre-NF518 ones, 0x00440770 / 0x00655B4E added to link 2.
# Stated before the run (R504-8): item 1: new = HEAD minus ?DestroyDrawQuestInfo / ?VecDel@T duplicates, added 0, control +1 ??1CDrawQuestInfo;
# item 2: the same, added 0, control +1 ??1CDrawQuestInfo. HEAD's ClearGui and the two NF518 @OnDie@4 duplicates are expected gone on both sides.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP25
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
FABLE_ROOT=$A/work/root_head python3 -I -B $A/tools/census_cc.py $A/work/cen3 $A/work/cen3_set.txt > $A/work/cen3.out 2>&1
obj() { if [ -f $A/work/cen3/$1.obj ]; then echo $A/work/cen3/$1.obj; elif [ -f $A/work/cen1/$1.obj ]; then echo $A/work/cen1/$1.obj; else echo $A/work/cen2/$1.obj; fi; }
L=$A/work/link1b; mkdir -p $L; S1=""; for a in $(cat $A/work/link1_set.txt); do S1="$S1 $(obj $a)"; done
O=$A/work/obj_i1
timeout 900 python3 -I -B $A/tools/link_dups.py $L unit $S1 $O/head_00443d70.obj $O/head_00444eb0.obj -- $S1 $O/new_00443d70.obj $O/new_00444eb0.obj > $L/unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $L control $S1 $O/new_00443d70.obj $O/new_00444eb0.obj -- $S1 $O/new_00443d70.obj $O/new_00444eb0.obj $A/work/plant/qi_plant.obj > $L/control.txt 2>&1
L=$A/work/link2b; mkdir -p $L; S2=""; for a in $(cat $A/work/link2_set_all.txt) 00440770 00655b4e; do S2="$S2 $(obj $a)"; done
H="$A/work/obj_i2/head_0043b570.obj $O/head_00443d70.obj $O/head_00444eb0.obj"; N="$A/work/obj_i2/new_0043b570.obj $O/new_00443d70.obj $O/new_00444eb0.obj"
timeout 900 python3 -I -B $A/tools/link_dups.py $L unit $S2 $H -- $S2 $N > $L/unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $L control $S2 $N -- $S2 $N $A/work/plant/qi_plant.obj > $L/control.txt 2>&1
echo JOBDONE > $A/work/relink.done
