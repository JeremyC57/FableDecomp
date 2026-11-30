#!/usr/bin/env bash
# link_i1.sh (HP19): item 1 definer link HEAD v new (0x00686240 + HEAD census objects of every landed namer of the float TransferIn
# self and the callee selves), then the control (+ a copy of the new 0x00686240 object: one strong external, the CEntry self).
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP24
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
C=$A/work/census; O=$A/evidence/i1/link; mkdir -p $O $A/work/plant
L=""; for a in $(cat $A/work/cen_i1.txt); do L="$L $C/$a.obj"; done
H=$A/work/obj_i1/head_00686240.obj; N=$A/work/obj_i1/new_00686240.obj
cp $N $A/work/plant/00686240_new_copy.obj
timeout 900 python3 -I -B $A/tools/link_dups.py $O unit $L $H -- $L $N > $O/unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $O control $L $N -- $L $N $A/work/plant/00686240_new_copy.obj > $O/control.txt 2>&1
echo LINKDONE > $A/work/link_i1.done
