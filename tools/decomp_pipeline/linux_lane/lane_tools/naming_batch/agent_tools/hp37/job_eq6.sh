#!/usr/bin/env bash
export S=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad PYTHONDONTWRITEBYTECODE=1; A=$S/w22/agentHP37; E=$A/work/eq6; cd /home/user/FableDecomp
timeout 3000 python3 -I -B $A/tools/equiv_check.py $(pwd)/rebuild/include $E/new $E/real.tsv $A/work/closure_u6.txt > $E/real.log 2>&1
timeout 3000 python3 -I -B $A/tools/equiv_check.py $(pwd)/rebuild/include $E/tok $E/tok.tsv $A/work/closure_u6.txt > $E/tok.log 2>&1
echo JOBDONE > $E/done
