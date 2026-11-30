#!/usr/bin/env bash
# vtc_batch.sh <NN>: HP24 item 3, one census batch: HEAD census objects (catalog flags, root_head) of work/vtc/batch_<NN> (<= 200 rows), then
# vt_census.py over them into work/vtc/vt_<NN>.tsv. One job; per-row timeout 900 inside census_cc.py.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP25
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
n=$1; C=$A/work/vtc/obj; mkdir -p $C
FABLE_ROOT=$A/work/root_head python3 -I -B $A/tools/census_cc.py $C $A/work/vtc/batch_$n > $A/work/vtc/cen_$n.out 2>&1
timeout 900 python3 -I -B $A/tools/vt_census.py $C $A/work/vtc/batch_$n $A/work/vtc/vt_$n.tsv > $A/work/vtc/vt_$n.sum 2>&1
echo JOBDONE > $A/work/vtc/b_$n.done
