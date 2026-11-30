#!/usr/bin/env bash
# job_i5.sh: R522-3 / F522-4 header opt-ins: mirrors (new3 / tok3 = repo + every HP28 header), includer closure of the two headers, equiv real + token.
B=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP28
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; W=$B/work
python3 -I -B $B/tools/mkinc.py $W/inc_new3 $B/HEADERS/rebuild/include > $W/mkinc_new3.log 2>&1
python3 -I -B $B/tools/mkinc.py $W/inc_tok3 $B/HEADERS/rebuild/include tok > $W/mkinc_tok3.log 2>&1
python3 -I -B $B/tools/hclosure.py $W/inc_head $W/clos_i5a.txt engine/CTBaseSingletonNoDefaultAlloc.h > $W/clos_i5a.log 2>&1
python3 -I -B $B/tools/hclosure.py $W/inc_head $W/clos_i5b.txt engine/CTCHaste.h > $W/clos_i5b.log 2>&1
cat $W/clos_i5a.txt $W/clos_i5b.txt | sort -u > $W/clos_i5.txt
E=$B/tools/equiv_check.py
timeout 900 python3 -I -B $E $W/inc_head $W/inc_new3 $B/evidence/i5/equiv_real.tsv $W/clos_i5.txt > $B/evidence/i5/equiv_real.log 2>&1
timeout 900 python3 -I -B $E $W/inc_head $W/inc_tok3 $B/evidence/i5/equiv_tok.tsv $W/clos_i5.txt > $B/evidence/i5/equiv_tok.log 2>&1
echo JOBDONE > $W/i5.done
