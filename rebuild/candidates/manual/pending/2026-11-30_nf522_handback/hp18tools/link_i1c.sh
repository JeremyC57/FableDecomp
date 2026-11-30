#!/usr/bin/env bash
# link_i1c.sh: item 1 definer-link controls, rerun: plant A (strong QAE..AAM) and plant B (a copy of the new 0x00816000 object).
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF522
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
FABLE_ROOT=$A/work/root_head timeout 900 python3 -I -B $A/tools/ccl.py $A/work/plant/plant_aam.cpp $A/work/plant/plant_aam.obj > $A/work/plant/plant_aam.log 2>&1
C=$A/work/census; o() { ls $A/work/$1/$2/$3/wd/*/*/$3/$3.obj; }
cp $(o g_i1n new 00816000) $A/work/plant/00816000_new_copy.obj
L=""; for a in 0040f7b0 005663c0 005dc8b0 005dca60 006159a0 00678760 00686240 009e81e0 009e84d0 0099f690 009e5170 009ba900 009baa90 009ba650 009ba6f0 0067f9b0 0067fdb0 0067fdd0; do L="$L $C/$a.obj"; done
N="$(o g_i1n new 00816000) $(o g_i1n new 00816150) $(o g_i1n new 0040f7e0)"
O=$A/evidence/i1/link
timeout 900 python3 -I -B $A/tools/link_dups.py $O controlA $L $N -- $L $N $A/work/plant/plant_aam.obj > $O/controlA.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $O controlB $L $N -- $L $N $A/work/plant/00816000_new_copy.obj > $O/controlB.txt 2>&1
echo LINKDONE > $A/work/link_i1c.done
