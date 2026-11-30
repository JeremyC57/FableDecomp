#!/usr/bin/env bash
# vt_ctl3.sh: item 3 ??_7 control: the new 0x0064E0A1 row compiled (/O1 as its pragma) against root_new with an overlay header that
# drops the ClearPrimitivesIfNecessary override; slot 0 must turn into the CDrawBase symbol.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF521
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
FABLE_ROOT=$A/work/root_new FABLE_HDR_OVERLAY=$A/work/ovl_ctl timeout 900 python3 -I -B $A/tools/ccl.py $A/rows/i3/0064e0a1.cpp $A/work/vt_ctl/0064e0a1_ctl.obj > $A/work/vt_ctl/ccl.log 2>&1
python3 -I -B $A/tools/vtslots.py $A/work/vt_ctl/0064e0a1_ctl.obj '??_7CDrawStatUpdates@NPlayerGui@@6B@' > $A/work/vt_ctl/slots.txt 2>&1
echo VTDONE > $A/work/vt_ctl/done
