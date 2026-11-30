#!/usr/bin/env bash
# link_i3.sh: item 3 census objects, the ??_7 drop-override control, the definer links HEAD v new + planted copies.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF521
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
printf "00442760\n00644627\n00437930\n0064e0a1\n" > $A/work/cen_i3.txt
FABLE_ROOT=$A/work/root_head python3 -I -B $A/tools/census_cc.py $A/work/census3 $A/work/cen_i3.txt > $A/work/census_i3.out 2>&1
FABLE_ROOT=$A/work/root_new timeout 900 python3 -I -B $A/tools/ccl.py $A/work/plant/0064dd4d_vtctl.cpp $A/work/plant/0064dd4d_vtctl.obj > $A/work/plant/0064dd4d_vtctl.log 2>&1
C=$A/work/census3; o() { ls $A/work/$1/$2/$3/wd/*/*/$3/$3.obj; }
cp $(o g_i3n new 0064dd4d) $A/work/plant/0064dd4d_new_copy.obj; cp $(o g_i3n new 00437920) $A/work/plant/00437920_new_copy.obj
L="$C/00442760.obj $C/00644627.obj $C/00437930.obj $C/0064e0a1.obj"
H="$(o g_i3n head 0064dd4d) $(o g_i3n head 00437920) $(o g_i3n head 00439070)"; N="$(o g_i3n new 0064dd4d) $(o g_i3n new 00437920) $(o g_i3n new 00439070)"
O=$A/evidence/i3/link; mkdir -p $O
timeout 900 python3 -I -B $A/tools/link_dups.py $O unit $L $H -- $L $N > $O/unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $O control $L $N -- $L $N $A/work/plant/0064dd4d_new_copy.obj $A/work/plant/00437920_new_copy.obj > $O/control.txt 2>&1
echo LINKDONE > $A/work/link_i3.done
