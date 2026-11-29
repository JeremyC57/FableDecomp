#!/usr/bin/env bash
# link_i1.sh: HP14 item 1 definer link (RHP8-6): the 64 census source objects (rows naming CTCPhysicsLight / CTCPhysicsControlled at
# HEAD, plus the definer 0x00724010) with the unit's HEAD objects, then with its new objects; control = new set + a copy of the new
# 0x007232E0 object (stated before the run: exactly +1 duplicate, ?OnCreate@CTCPhysicsLight@@UAEXXZ, its one strong external definition).
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP15
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; O=$A/evidence/i1/link; mkdir -p $O $A/work/plant1
C=$(ls $A/work/census_i1/*.obj | tr '\n' ' ')
G=$A/work/grade_i1; GS=$A/work/grade_i1s0
H="$G/head/007232e0/wd/00/72/007232e0/007232e0.obj $G/head/00723320/wd/00/72/00723320/00723320.obj $G/head/00723360/wd/00/72/00723360/00723360.obj $GS/head/00724f80/wd/00/72/00724f80/00724f80.obj"
N="$G/new/007232e0/wd/00/72/007232e0/007232e0.obj $G/new/00723320/wd/00/72/00723320/00723320.obj $G/new/00723360/wd/00/72/00723360/00723360.obj $GS/new/00724f80/wd/00/72/00724f80/00724f80.obj"
cp $G/new/007232e0/wd/00/72/007232e0/007232e0.obj $A/work/plant1/007232e0_new_copy.obj
timeout 900 python3 -I -B $A/tools/link_dups.py $O unit $C $H -- $C $N > $O/unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $O control $C $N -- $C $N $A/work/plant1/007232e0_new_copy.obj > $O/control.txt 2>&1
echo LINKDONE > $A/work/link_i1.done
