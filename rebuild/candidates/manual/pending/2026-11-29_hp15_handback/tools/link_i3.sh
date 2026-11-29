#!/usr/bin/env bash
# link_i3.sh: HP14 item 3 namers' HEAD census compile, then the definer link HEAD v new + planted control.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP15
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; O=$A/evidence/i3/link; mkdir -p $O $A/work/plant3
FABLE_ROOT=$A/work/root_head python3 -I -B $A/tools/census_cc.py $A/work/census_i3 $A/work/c3_src.txt > $A/work/census_i3.out 2>&1
C=$(ls $A/work/census_i3/*.obj | tr '\n' ' '); G=$A/work/grade_i3
H="$(find $A/work/grade_i3s0/head/004374f0 -name 004374f0.obj) $(find $G/head/00437840 -name 00437840.obj) $(find $G/head/00437860 -name 00437860.obj) $(find $G/head/004378d0 -name 004378d0.obj)"
N="$(find $G/new/004374f0 -name 004374f0.obj) $(find $G/new/00437840 -name 00437840.obj) $(find $G/new/00437860 -name 00437860.obj) $(find $G/new/004378d0 -name 004378d0.obj)"
cp $(find $G/new/00437840 -name 00437840.obj) $A/work/plant3/00437840_new_copy.obj
timeout 900 python3 -I -B $A/tools/link_dups.py $O unit $C $H -- $C $N > $O/unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $O control $C $N -- $C $N $A/work/plant3/00437840_new_copy.obj > $O/control.txt 2>&1
echo LINKDONE > $A/work/link_i3.done
