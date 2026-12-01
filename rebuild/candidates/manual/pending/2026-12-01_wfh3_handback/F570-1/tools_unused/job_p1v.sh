#!/usr/bin/env bash
[ -e /tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/LANDING_IN_PROGRESS ] && { echo 'LANDING_IN_PROGRESS: refused'; exit 3; }
# job_p1v.sh: include trees (head / new / token), sandbox roots, payloads, strict vland HEAD (root_head) v new (root_new). Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/wfh3/F570-1
export S=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; W=$A/work
B="00730580 00731170 007f4e80 007f4ed0 007f5050"
cat .git/refs/heads/FullDecomp > $W/p1v.head
[ -e $W/inc_head ] || python3 -I -B $A/tools/mkinc.py $W/inc_head > $W/mkinc_head.log 2>&1
[ -e $W/inc_new ] || python3 -I -B $A/tools/mkinc.py $W/inc_new $A/HEADERS/rebuild/include > $W/mkinc_new.log 2>&1
[ -e $W/inc_tok ] || python3 -I -B $A/tools/mkinc.py $W/inc_tok $A/HEADERS/rebuild/include token > $W/mkinc_tok.log 2>&1
INC=head bash $A/tools/mkroot.sh head > $W/mkroot.log 2>&1; INC=new bash $A/tools/mkroot.sh new >> $W/mkroot.log 2>&1
P=""; for a in $B; do P="$P $a=$A/rows/i1/$a.cpp"; done
timeout 900 python3 -I -B $A/tools/mkpair.py $W/pay_p1 $P > $W/mkpair_p1.log 2>&1
ROOTDIR=$W/root_head bash $A/tools/grade.sh $W/pay_p1/head $W/g_p1/head $B
ROOTDIR=$W/root_new bash $A/tools/grade.sh $W/pay_p1/new $W/g_p1/new $B
echo JOBDONE > $W/p1v.done
