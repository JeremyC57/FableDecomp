#!/usr/bin/env bash
# link_hp22_i2b.sh (HP22 item 2, RHP8-6): the item 2 link set + the three landed rows whose Leaf / self the 0x00442DA0 object newly emits as pick-any
# copies (0x0041C4A0 ??1CEnginePrimitiveHandle, 0x0041BE70 ?Clear@CEnginePrimitiveHandle, 0x0041C500 ??_GCEnginePrimitiveHandle; pk EQ 93 / 57 / 114),
# HEAD v new. Stated before the run (R504-8): new duplicates = HEAD's tuples, added 0 (the gained copies are pick-any and HEAD 0x00441CB0 already
# emits the same three).
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP23
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
C=$A/work/cen_l2; O=$A/work/obj_i2
FABLE_ROOT=$A/work/root_head python3 -I -B $A/tools/census_cc.py $C $A/work/link2b_add.txt > $A/work/cen_l2b.out 2>&1
L=$A/work/link2; S2=""; for a in $(cat $A/work/link2_set.txt $A/work/link2b_add.txt); do S2="$S2 $C/$a.obj"; done
timeout 900 python3 -I -B $A/tools/link_dups.py $L unitb $S2 $O/head_00441cb0.obj $O/head_00442da0.obj -- $S2 $O/new_00441cb0.obj $O/new_00442da0.obj > $L/unitb.txt 2>&1
echo JOBDONE > $A/work/link2b.done
