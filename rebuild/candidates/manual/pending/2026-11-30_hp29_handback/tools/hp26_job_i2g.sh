#!/usr/bin/env bash
# job_i2g.sh: item 2 grades, strict headers, HEAD (root_head, no overlay) then new (root_new: inc_new = HEAD include + the three HP26 headers);
# then equiv_check over the includer closure HEAD v new and HEAD v token tree (gcc cpp, after the compiles).
W=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP26
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; unset FABLE_HDR_OVERLAY
P=$W/work/pay_i2
ROOTDIR=$W/work/root_head bash $W/tools/grade.sh $P/head $W/work/g_i2s/head 0064e83f
ROOTDIR=$W/work/root_new bash $W/tools/grade.sh $P/new $W/work/g_i2s/new 0064e83f
cd /home/user/FableDecomp; export PYTHONDONTWRITEBYTECODE=1
E=$W/tools/equiv_check.py; mkdir -p $W/evidence/i2
timeout 900 python3 -I -B $E $W/work/inc_head $W/work/inc_new $W/evidence/i2/equiv_real.tsv $W/work/clos_i2.txt > $W/evidence/i2/equiv_real.log 2>&1
timeout 900 python3 -I -B $E $W/work/inc_head $W/work/inc_tok $W/evidence/i2/equiv_tok.tsv $W/work/clos_i2.txt > $W/evidence/i2/equiv_tok.log 2>&1
echo JOBDONE > $W/work/i2g.done
