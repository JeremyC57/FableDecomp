#!/usr/bin/env bash
# recheck_hp22_i1.sh (HP22): after NF515 landed: HEAD payloads re-pulled (mkpair into pay_i1r), HEAD strict grades of the 4 rows again, the scratch
# 0x0043B570 gate and its control recompiled on root_gate (pk follows outside), then the tracker pair again. Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP25
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
R=$A/rows/i1; P=$A/work/pay_i1r
python3 -I -B $A/tools/mkpair.py $P 00443140=$R/00443140.cpp 00443bb0=$R/00443bb0.cpp 00444d70=$R/00444d70.cpp 00646567=$R/00646567.cpp,$R/00646567_test.cpp > $A/work/mkpair_i1r.log 2>&1
ROOTDIR=$A/work/root_head bash $A/tools/grade.sh $P/head $A/work/g_i1r/head 00443140 00443bb0 00444d70 00646567
O=$A/work/obj_i1r; mkdir -p $O
FABLE_ROOT=$A/work/root_gate timeout 900 python3 -I -B $A/tools/ccl.py $A/rows/i1/0043b570_2dt.cpp $O/scr_0043b570_2dt.obj > $O/scr.log 2>&1
FABLE_ROOT=$A/work/root_gate timeout 900 python3 -I -B $A/tools/ccl.py $S/w22/agentHP21/rows/i3/0043b570_hp.cpp $O/ctl_0043b570_hp.obj > $O/ctl.log 2>&1
s=$(awk -F'\t' '$1=="0043b570"{print $3}' $A/work/cat.tsv)
FABLE_ROOT=$A/work/root_head timeout 900 python3 -I -B $A/tools/ccl.py rebuild/src/compiled/$s $O/head_0043b570.obj > $O/head_0043b570.log 2>&1
echo CCDONE > $O/cc.done
bash $A/tools/trkpair.sh i1r $A/work/spec_i1.json
echo JOBDONE > $A/work/recheck_i1.done
