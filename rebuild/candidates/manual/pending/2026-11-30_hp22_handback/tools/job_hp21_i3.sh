#!/usr/bin/env bash
# job_hp21_i3.sh (HP21): item 3 objects after the header gained AddPerceivingThing / RemovePerceivingThing: HEAD + new 0x004378F0 / 0x00437900,
# new 0x00441C20 / 0x00442D30 and the scratch again; then payloads and grades STRICT=0 / strict HEAD v new, strict leaf new (4 rows). Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP22
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
O=$A/work/obj_i3; R=$A/rows/i3
for a in 004378f0 00437900; do
  s=$(awk -F'\t' -v a=$a '$1==a{print $3}' $A/work/cat.tsv)
  FABLE_ROOT=$A/work/root_head timeout 900 python3 -I -B $A/tools/ccl.py rebuild/src/compiled/$s $O/head_$a.obj > $O/head_$a.log 2>&1
done
for a in 004378f0 00437900 00441c20 00442d30; do FABLE_ROOT=$A/work/root_new timeout 900 python3 -I -B $A/tools/ccl.py $R/$a.cpp $O/new_$a.obj > $O/new_$a.log 2>&1; done
FABLE_ROOT=$A/work/root_gate timeout 900 python3 -I -B $A/tools/ccl.py $R/0043b570_hp.cpp $O/scr_0043b570_hp.obj > $O/scr_0043b570_hp.log 2>&1
P=$A/work/pay_i3
python3 -I -B $A/tools/mkpair.py $P 00441c20=$R/00441c20.cpp 00442d30=$R/00442d30.cpp 004378f0=$R/004378f0.cpp 00437900=$R/00437900.cpp > $A/work/mkpair_i3.log 2>&1
STRICT=0 bash $A/tools/gradepair.sh $P $A/work/g_i3n 00441c20 00442d30 004378f0 00437900
bash $A/tools/gradepair.sh $P $A/work/g_i3s 00441c20 00442d30 004378f0 00437900
LANDVERIFY_STRICT_LEAF=1 STRICT=0 ROOTDIR=$A/work/root_new bash $A/tools/grade.sh $P/new $A/work/g_i3sl/new 00441c20 00442d30 004378f0 00437900
echo JOBDONE > $A/work/job_i3.done
