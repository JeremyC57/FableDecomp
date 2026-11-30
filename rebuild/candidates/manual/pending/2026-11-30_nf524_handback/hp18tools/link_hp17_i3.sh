#!/usr/bin/env bash
# link_hp17_i3.sh: item 3 definer link (0x00442760 HEAD compile + the three unit objects HEAD v new; control + a copy of the new
# 0x0064E0A1 object), then the item 3 tracker pair. One sequential job.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF524
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
printf "00442760\n00644393\n" > $A/work/cen3_src.txt
FABLE_ROOT=$A/work/root_head python3 -I -B $A/tools/census_cc.py $A/work/census3 $A/work/cen3_src.txt > $A/work/census3.out 2>&1
C=$A/work/census3; o() { ls $1/$2/wd/*/*/$2/$2.obj; }; G=$A/work/g_i3n
H="$(o $G/head 00437930) $(o $G/head 0043a080) $(o $G/head 0064e0a1)"; N="$(o $G/new 00437930) $(o $G/new 0043a080) $(o $G/new 0064e0a1)"
cp $(o $G/new 0064e0a1) $A/work/plant/0064e0a1_new_copy.obj
O=$A/evidence/i3/link; mkdir -p $O
timeout 900 python3 -I -B $A/tools/link_dups.py $O unit $C/00442760.obj $C/00644393.obj $H -- $C/00442760.obj $C/00644393.obj $N > $O/unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $O control $C/00442760.obj $C/00644393.obj $N -- $C/00442760.obj $C/00644393.obj $N $A/work/plant/0064e0a1_new_copy.obj > $O/control.txt 2>&1
bash $A/tools/trkpair2.sh i3 $A/evidence/i3/spec_i3.json
echo DONE3 > $A/work/link3.done
