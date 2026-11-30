#!/usr/bin/env bash
# job_hp25_i2.sh (HP25): item 2: payload (mkpair) and grades STRICT=0 / strict HEAD (root_head) v new (root_new2) of 0x0043B570, strict leaf new;
# then the HEAD census objects (root_head) of the drawer-family rows / gained-Leaf rows not in cen1 (cen2). Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP25
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
P=$A/work/pay_i2
python3 -I -B $A/tools/mkpair.py $P 0043b570=$A/rows/i2/0043b570.cpp > $A/work/mkpair_i2.log 2>&1
STRICT=0 ROOTDIR=$A/work/root_head bash $A/tools/grade.sh $P/head $A/work/g_i2n/head 0043b570
STRICT=0 ROOTDIR=$A/work/root_new2 bash $A/tools/grade.sh $P/new $A/work/g_i2n/new 0043b570
ROOTDIR=$A/work/root_head bash $A/tools/grade.sh $P/head $A/work/g_i2s/head 0043b570
ROOTDIR=$A/work/root_new2 bash $A/tools/grade.sh $P/new $A/work/g_i2s/new 0043b570
LANDVERIFY_STRICT_LEAF=1 STRICT=0 ROOTDIR=$A/work/root_new2 bash $A/tools/grade.sh $P/new $A/work/g_i2sl/new 0043b570
FABLE_ROOT=$A/work/root_head python3 -I -B $A/tools/census_cc.py $A/work/cen2 $A/work/cen2_set2.txt > $A/work/cen2.out 2>&1
echo JOBDONE > $A/work/job_i2.done
