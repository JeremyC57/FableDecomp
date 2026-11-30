#!/usr/bin/env bash
# cc_hp21_i2.sh (HP21): item 2 deciding objects: HEAD objects of 0x00441800 0x00442960 0x00444050 (root_head, landed sources), new objects
# (root_new, rows/i2), and the scratch 0x0043B570 (root_gate: inc_new + the Health ctor opt-in). Sequential, one job.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP24
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
O=$A/work/obj_i2; mkdir -p $O
for a in 00441800 00442960 00444050; do
  s=$(awk -F'\t' -v a=$a '$1==a{print $3}' $A/work/cat.tsv)
  FABLE_ROOT=$A/work/root_head timeout 900 python3 -I -B $A/tools/ccl.py rebuild/src/compiled/$s $O/head_$a.obj > $O/head_$a.log 2>&1
  FABLE_ROOT=$A/work/root_new timeout 900 python3 -I -B $A/tools/ccl.py $A/rows/i2/$a.cpp $O/new_$a.obj > $O/new_$a.log 2>&1
done
FABLE_ROOT=$A/work/root_gate timeout 900 python3 -I -B $A/tools/ccl.py $A/rows/i2/0043b570_hea.cpp $O/scr_0043b570_hea.obj > $O/scr_0043b570_hea.log 2>&1
echo CCDONE > $O/cc.done
