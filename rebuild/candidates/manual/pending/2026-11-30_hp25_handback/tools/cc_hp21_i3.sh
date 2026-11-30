#!/usr/bin/env bash
# cc_hp21_i3.sh (HP21): item 3 deciding objects: HEAD 0x00441C20 / 0x00442D30 (root_head), new (root_new, rows/i3), and the scratch 0x0043B570
# with Health and Perceivers on their headers (root_gate). Sequential, one job.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP25
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
O=$A/work/obj_i3; mkdir -p $O
for a in 00441c20 00442d30; do
  s=$(awk -F'\t' -v a=$a '$1==a{print $3}' $A/work/cat.tsv)
  FABLE_ROOT=$A/work/root_head timeout 900 python3 -I -B $A/tools/ccl.py rebuild/src/compiled/$s $O/head_$a.obj > $O/head_$a.log 2>&1
  FABLE_ROOT=$A/work/root_new timeout 900 python3 -I -B $A/tools/ccl.py $A/rows/i3/$a.cpp $O/new_$a.obj > $O/new_$a.log 2>&1
done
FABLE_ROOT=$A/work/root_gate timeout 900 python3 -I -B $A/tools/ccl.py $A/rows/i3/0043b570_hp.cpp $O/scr_0043b570_hp.obj > $O/scr_0043b570_hp.log 2>&1
echo CCDONE > $O/cc.done
