#!/usr/bin/env bash
# link_hp17_i2.sh: item 2 definer link on the final objects (census objects from link_hp17.sh's census run).
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF521
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
C=$A/work/census; o() { ls $1/$2/wd/*/*/$2/$2.obj; }
H3=$(o $A/work/g_i2n/head 00816000); H4=$(o $A/work/g_i2n/head 00816150); N3=$(o $A/work/g_i2dn/new 00816000); N4=$(o $A/work/g_i2dn/new 00816150)
cp $N3 $A/work/plant/00816000_new_copy.obj
L2="$C/009ba900.obj $C/009ba6f0.obj $C/0099f690.obj $C/009ba650.obj $C/009e5170.obj $C/009baa90.obj $C/0040f7e0.obj"
O=$A/evidence/i2/link; mkdir -p $O
timeout 900 python3 -I -B $A/tools/link_dups.py $O unit $L2 $H3 $H4 -- $L2 $N3 $N4 > $O/unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $O control $L2 $N3 $N4 -- $L2 $N3 $N4 $A/work/plant/00816000_new_copy.obj > $O/control.txt 2>&1
echo LINKDONE > $A/work/link2.done
