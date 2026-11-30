#!/usr/bin/env bash
# job_ipl2.sh: RHP8-6 second set for the CIntelligentPointer unit: HEAD objects of the 13 landed rows whose leaf is a ??0?$CIntelligentPointer<T>
# default ctor the new rows gain (pick-any), linked with the 15 emitters + the 15 rows HEAD v new. Stated before the run: those ctor rows
# define their leaf as the header's inline (pick-any) ctor or out of line; added duplicates 0 expected; any added duplicate is a hold.
B=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP30
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset FABLE_HDR_OVERLAY TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; W=$B/work
A=""; for a in 008fea13 007de1b0 008fe983 00654893 008fe971 006b2500 00717f90 008fe9ef 008fe9dd 008fe9a7 008fe9cb 008fe9b9 008fe995; do A="$A $a=$(find rebuild/src/compiled -iname "*_${a}.cpp" | head -1)"; done
$B/tools/job_obj.sh $W/obj_ipc - $A
ROWS=$(cut -f2 $B/ip_pairs.tsv); C="$(ls $W/obj_ipw/*.obj | tr '\n' ' ') $(ls $W/obj_ipc/*.obj | tr '\n' ' ')"; H=""; N=""; for a in $ROWS; do H="$H $W/obj_iph/$a.obj"; N="$N $W/obj_ipn/$a.obj"; done
timeout 900 python3 -I -B $B/tools/link_dups.py $W/link_ip unit2 $C $H -- $C $N > $W/link_ip/unit2.txt 2>&1
echo JOBDONE > $W/ipl2.done
