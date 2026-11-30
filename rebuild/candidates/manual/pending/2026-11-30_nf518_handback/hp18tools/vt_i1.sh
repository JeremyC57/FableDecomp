#!/usr/bin/env bash
# vt_i1.sh: HP14 item 1 probe set, back to back (one job): new (all flat opt-ins defined, RHP11-1), control (OnCreate dropped),
# the row-model probe (the row's local CTCPhysicsLight: 3 letters over the base list), and RHP8-2's #error control.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF518
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; E=$A/evidence/i1
M="FABLE_RETAIL_CTCBASE FABLE_RETAIL_CTCPHYSICSBASE_VIRTUALS FABLE_RETAIL_CTCPHYSICSBASE_GETMASS FABLE_RETAIL_CTCPHYSICSBASE_FLAT_GETBOUNDINGINFO FABLE_RETAIL_CTCPHYSICSBASE_DUMMYRHSET"
python3 -B $A/tools/vtproof.py $A/work/root_new $E/vt_final.tsv new CTCPhysicsBase $M +engine/C3DVector.h
python3 -B $A/tools/vtproof.py $A/work/root_ctl $E/vt_final.tsv ctl_oncreate CTCPhysicsBase $M +engine/C3DVector.h
VT_HDR=CTCPhysicsBase python3 -B $A/tools/vtproof.py $A/work/root_new $E/vt_final.tsv rowmodel_light CTCPhysicsLight $M +engine/C3DVector.h "=struct CTCPhysicsLight : CTCPhysicsBase { bool AffectedByGravity : 1; virtual void OnCreate(); virtual void ResetPosition(const C3DVector& pos); virtual void Move(); };"
FABLE_ROOT=$A/work/root_new timeout 900 python3 -I -B $A/tools/ccl.py $A/work/errctl.cpp $A/work/errctl.obj /Zs > $E/errctl.txt 2>&1
echo VTDONE > $A/work/vt_i1.done
