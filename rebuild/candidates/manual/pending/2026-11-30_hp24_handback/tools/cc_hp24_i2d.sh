#!/usr/bin/env bash
# cc_hp24_i2d.sh (HP24): item 2 alternative (advisor): the two rows on HEAD's engine/CDrawMiniMap.h FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_TYPED_PASS26
# class instead of the new header, compiled on root_head (no header change).
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP24
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
O=$A/work/obj_i2
for a in 00443cf0 00444e90; do
  FABLE_ROOT=$A/work/root_head timeout 900 python3 -I -B $A/tools/ccl.py $A/rows/i2/${a}_typed.cpp $O/typed_$a.obj > $O/typed_$a.log 2>&1
done
echo JOBDONE > $A/work/cc_i2d.done
