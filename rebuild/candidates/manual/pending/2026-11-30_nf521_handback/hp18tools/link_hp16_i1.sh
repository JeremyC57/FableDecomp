#!/usr/bin/env bash
# link_hp16_i1.sh: item 1 definer link: 0x006B0780 HEAD object (census_cc, catalog flags) + 0x00724010 HEAD v new; control + a copy of the new object.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF521
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; O=$A/evidence/i1/link; mkdir -p $O $A/work/plant1
echo 006b0780 > $A/work/c1_src.txt
FABLE_ROOT=$A/work/root_head python3 -I -B $A/tools/census_cc.py $A/work/census_i1 $A/work/c1_src.txt > $A/work/census_i1.out 2>&1
C=$A/work/census_i1/006b0780.obj; G=$A/work/g_i1n
H=$G/head/00724010/wd/00/72/00724010/00724010.obj; N=$G/new/00724010/wd/00/72/00724010/00724010.obj
cp $N $A/work/plant1/00724010_new_copy.obj
timeout 900 python3 -I -B $A/tools/link_dups.py $O unit $C $H -- $C $N > $O/unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $O control $C $N -- $C $N $A/work/plant1/00724010_new_copy.obj > $O/control.txt 2>&1
echo LINKDONE > $A/work/link_i1.done
