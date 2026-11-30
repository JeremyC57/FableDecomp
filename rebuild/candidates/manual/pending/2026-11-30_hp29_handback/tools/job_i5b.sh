#!/usr/bin/env bash
# job_i5b.sh: equiv real + token over the R522-3 / F522-4 includer closure (hclosure on the repo include tree: 15 headers / 427 rows + CTCHaste 20 rows).
B=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP29
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; W=$B/work; E=$B/tools/equiv_check.py
timeout 900 python3 -I -B $E $W/inc_head $W/inc_new3 $B/evidence/i5/equiv_real.tsv $W/clos_i5.txt > $B/evidence/i5/equiv_real.log 2>&1
timeout 900 python3 -I -B $E $W/inc_head $W/inc_tok3 $B/evidence/i5/equiv_tok.tsv $W/clos_i5.txt > $B/evidence/i5/equiv_tok.log 2>&1
echo JOBDONE > $W/i5b.done
