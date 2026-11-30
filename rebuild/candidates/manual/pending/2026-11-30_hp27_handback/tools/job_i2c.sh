#!/usr/bin/env bash
# job_i2c.sh: item 2 unit (3 rows): payloads (mkpair on the current HEAD), strict vland HEAD (root_head) v new (root_new), then equiv_check
# HEAD v new and HEAD v token tree over the includer closure (stub dir in this folder). Sequential.
W=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP27
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset FABLE_HDR_OVERLAY TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
P=$W/work/pay_i2u
python3 -I -B $W/tools/mkpair.py $P 0064e83f=$W/rows/i2/0064e83f.cpp 00643de5=$W/rows/i2/00643de5.cpp 00644660=$W/rows/i2/00644660.cpp > $W/work/mkpair_i2u.log 2>&1
ROOTDIR=$W/work/root_head bash $W/tools/grade.sh $P/head $W/work/g_i2u/head 0064e83f 00643de5 00644660
ROOTDIR=$W/work/root_new bash $W/tools/grade.sh $P/new $W/work/g_i2u/new 0064e83f 00643de5 00644660
E=$W/tools/equiv_check.py
timeout 900 python3 -I -B $E $W/work/inc_head $W/work/inc_new $W/evidence/i2/equiv_real2.tsv $W/work/clos_i2.txt > $W/evidence/i2/equiv_real2.log 2>&1
timeout 900 python3 -I -B $E $W/work/inc_head $W/work/inc_tok $W/evidence/i2/equiv_tok2.tsv $W/work/clos_i2.txt > $W/evidence/i2/equiv_tok2.log 2>&1
echo JOBDONE > $W/work/i2c.done
