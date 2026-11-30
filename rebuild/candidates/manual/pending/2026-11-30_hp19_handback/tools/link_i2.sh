#!/usr/bin/env bash
# link_i2.sh (HP19): item 2 definer link HEAD v new (0x0057D8BE + census2 objects), then the control (+ a copy of the new object).
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP19
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
C=$A/work/census2; O=$A/evidence/i2/link; mkdir -p $O $A/work/plant
L=""; for a in $(cat $A/work/cen_i2.txt); do L="$L $C/$a.obj"; done
H=$A/work/obj_i2/head_0057d8be.obj; N=$A/work/obj_i2/new_0057d8be.obj
cp $N $A/work/plant/0057d8be_new_copy.obj
timeout 900 python3 -I -B $A/tools/link_dups.py $O unit $L $H -- $L $N > $O/unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $O control $L $N -- $L $N $A/work/plant/0057d8be_new_copy.obj > $O/control.txt 2>&1
echo LINKDONE > $A/work/link_i2.done
