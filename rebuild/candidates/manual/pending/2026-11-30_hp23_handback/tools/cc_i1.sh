#!/usr/bin/env bash
# cc_i1.sh: item 1 objects HEAD v new of 0x00686240 (row default flags; HEAD root / new root). Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP23
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
O=$A/work/obj_i1; mkdir -p $O
FABLE_ROOT=$A/work/root_head timeout 900 python3 -I -B $A/tools/ccl.py rebuild/src/compiled/00/68/CPersistTraitsCAppearanceModifierGraphicsCEntry_TransferIn_00686240.cpp $O/head_00686240.obj > $O/head.log 2>&1
FABLE_ROOT=$A/work/root_new timeout 900 python3 -I -B $A/tools/ccl.py ${1:-$A/rows/i1/00686240.cpp} $O/${2:-new}_00686240.obj > $O/${2:-new}.log 2>&1
echo CCDONE >> $O/${2:-new}.log
