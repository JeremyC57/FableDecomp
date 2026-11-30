#!/usr/bin/env bash
# cc_i3.sh (HP19): item 3 new objects (new root) of the given rows: cc_i3.sh <addr>... from rows/i3/<addr>.cpp. Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP19
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
O=$A/work/obj_i3; mkdir -p $O
for a in "$@"; do FABLE_ROOT=$A/work/root_new timeout 900 python3 -I -B $A/tools/ccl.py $A/rows/i3/$a.cpp $O/new_$a.obj > $O/new_$a.log 2>&1; done
echo CCDONE > $O/cc.done
