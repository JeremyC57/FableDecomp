#!/usr/bin/env bash
# job_i1g.sh: item 1 gates, sequential: include mirrors (HEAD / new / token), roots, payloads (mkpair), strict vland HEAD v new and
# non-strict new, hclosure + equiv_check real and token over NPlayerGui_CDrawQuestInfo.h's includer closure.
B=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP29
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset FABLE_HDR_OVERLAY TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; W=$B/work
python3 -I -B $B/tools/mkinc.py $W/inc_head > $W/mkinc_head.log 2>&1
python3 -I -B $B/tools/mkinc.py $W/inc_new $B/HEADERS/rebuild/include > $W/mkinc_new.log 2>&1
python3 -I -B $B/tools/mkinc.py $W/inc_tok $B/HEADERS/rebuild/include tok > $W/mkinc_tok.log 2>&1
bash $B/tools/mkroot.sh head > $W/mkroot.log 2>&1; bash $B/tools/mkroot.sh new >> $W/mkroot.log 2>&1
timeout 900 python3 -I -B $B/tools/mkpair.py $W/pay_i1 0064f659=$B/rows/i1/0064f659.cpp 00655b33=$B/rows/i1/00655b33.cpp > $W/mkpair_i1.log 2>&1
ROOTDIR=$W/root_head bash $B/tools/grade.sh $W/pay_i1/head $W/g_i1/head 0064f659 00655b33
ROOTDIR=$W/root_new bash $B/tools/grade.sh $W/pay_i1/new $W/g_i1/new 0064f659 00655b33
STRICT=0 ROOTDIR=$W/root_new bash $B/tools/grade.sh $W/pay_i1/new $W/g_i1/new_ns 0064f659 00655b33
python3 -I -B $B/tools/hclosure.py $W/inc_head $W/clos_i1.txt engine/NPlayerGui_CDrawQuestInfo.h > $W/clos_i1.log 2>&1
E=$B/tools/equiv_check.py
timeout 900 python3 -I -B $E $W/inc_head $W/inc_new $B/evidence/i1/equiv_real.tsv $W/clos_i1.txt > $B/evidence/i1/equiv_real.log 2>&1
timeout 900 python3 -I -B $E $W/inc_head $W/inc_tok $B/evidence/i1/equiv_tok.tsv $W/clos_i1.txt > $B/evidence/i1/equiv_tok.log 2>&1
echo JOBDONE > $W/i1g.done
