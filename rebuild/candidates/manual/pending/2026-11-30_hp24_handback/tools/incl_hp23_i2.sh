#!/usr/bin/env bash
# incl_hp23_i2.sh (HP23 item 2, RHP14-1 includer proof beside equiv_check): the 4 landed includers of NPlayerGui_CDrawAbilityButtons.h compiled
# on root_new2 (catalog flags, census_cc), to compare with their HEAD census objects (work/cen_l2) by bytes and symbol table (objeq.sh).
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP24
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
C=$A/work/incl_i2; mkdir -p $C
FABLE_ROOT=$A/work/root_new2 python3 -I -B $A/tools/census_cc.py $C $A/work/clos_i2.txt > $A/work/incl_i2.out 2>&1
echo JOBDONE > $A/work/incl_i2.done
