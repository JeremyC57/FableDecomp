#!/usr/bin/env bash
# cc_hp22_i1.sh (HP22): item 1 deciding objects: HEAD 0x00443140 / 0x00443BB0 / 0x00444D70 (root_head), new (root_new, rows/i1), the scratch
# 0x0043B570 with 2DText on its header and HP21's Perceivers scratch as the control (root_gate); then the r449d strict check of 0x00646567's
# HEAD text on root_head v root_new (the one row the new header flips statically). Sequential, one job.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP23
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
O=$A/work/obj_i1; mkdir -p $O
for a in 00443140 00443bb0 00444d70; do
  s=$(awk -F'\t' -v a=$a '$1==a{print $3}' $A/work/cat.tsv)
  FABLE_ROOT=$A/work/root_head timeout 900 python3 -I -B $A/tools/ccl.py rebuild/src/compiled/$s $O/head_$a.obj > $O/head_$a.log 2>&1
  FABLE_ROOT=$A/work/root_new timeout 900 python3 -I -B $A/tools/ccl.py $A/rows/i1/$a.cpp $O/new_$a.obj > $O/new_$a.log 2>&1
done
FABLE_ROOT=$A/work/root_gate timeout 900 python3 -I -B $A/tools/ccl.py $A/rows/i1/0043b570_2dt.cpp $O/scr_0043b570_2dt.obj > $O/scr_0043b570_2dt.log 2>&1
FABLE_ROOT=$A/work/root_gate timeout 900 python3 -I -B $A/tools/ccl.py $S/w22/agentHP21/rows/i3/0043b570_hp.cpp $O/ctl_0043b570_hp.obj > $O/ctl_0043b570_hp.log 2>&1
echo CCDONE > $O/cc.done
P=$A/work/pay_r449d; s=$(awk -F'\t' -v a=00646567 '$1==a{print $3}' $A/work/cat.tsv)
python3 -I -B $A/tools/mkpair.py $P 00646567=rebuild/src/compiled/$s > $A/work/mkpair_r449d.log 2>&1
bash $A/tools/gradepair.sh $P $A/work/g_r449d 00646567
echo JOBDONE > $A/work/cc_i1.done
