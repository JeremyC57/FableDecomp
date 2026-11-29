#!/usr/bin/env bash
# linkctl482.sh <batch>: planted control for the batch's /FORCE link gate (GOTCHAS NF424: every link gate needs a control that fires).
# Links the batch's NEW objects + definers twice over (a copy of the first row's new object under another path added to the set) with
# link377.py; the control passes when the log reports at least one LNK2005 / LNK4006 duplicate. Output evidence/link_<b>ctl.txt.
set -u
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; W=$S/w22/agentNF484; b=$1
source $S/wine/env.sh >/dev/null 2>&1; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1
cd $W; mkdir -p work/ctl_$b/x/00/00/dup
N=$(for a in $(cat batches/$b/rows.txt); do ls $W/work/wd_${b}n/*/*/$a/$a.obj; done)
D=$(for t in $(cat work/${b}_tg.txt); do ls $W/work/g/${t}_D/$t.obj 2>/dev/null; done)
first=$(echo $N | awk '{print $1}'); cp $first $W/work/ctl_$b/x/00/00/dup/dup.obj
timeout 900 python3 tools/link377.py ${b}ctl '^$' $D $N -- $D $N $W/work/ctl_$b/x/00/00/dup/dup.obj > work/ctl_$b.out 2>&1
echo CTL_DONE > work/ctl_$b.done
