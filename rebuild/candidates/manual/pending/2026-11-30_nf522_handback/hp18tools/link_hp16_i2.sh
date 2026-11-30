#!/usr/bin/env bash
# link_hp16_i2.sh: item 2 definer link: text namers of the two new selves + 0x0064E0DA (the Leaf the unit gains), HEAD compiles
# (census_cc, catalog flags), with the two unit objects HEAD v new; control + a copy of the new 0x00437930 object.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF522
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; O=$A/evidence/i2/link; mkdir -p $O $A/work/plant2
FABLE_ROOT=$A/work/root_head python3 -I -B $A/tools/census_cc.py $A/work/census_i2 $A/work/c2_src.txt > $A/work/census_i2.out 2>&1
C=$(ls $A/work/census_i2/*.obj | tr '\n' ' '); G=$A/work/g_i2n
H="$(find $G/head/00437800 -name 00437800.obj) $(find $G/head/00437930 -name 00437930.obj)"
N="$(find $G/new/00437800 -name 00437800.obj) $(find $G/new/00437930 -name 00437930.obj)"
cp $(find $G/new/00437930 -name 00437930.obj) $A/work/plant2/00437930_new_copy.obj
timeout 900 python3 -I -B $A/tools/link_dups.py $O unit $C $H -- $C $N > $O/unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $O control $C $N -- $C $N $A/work/plant2/00437930_new_copy.obj > $O/control.txt 2>&1
echo LINKDONE > $A/work/link_i2.done
