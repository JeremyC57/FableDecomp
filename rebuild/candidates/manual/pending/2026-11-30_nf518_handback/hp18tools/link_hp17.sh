#!/usr/bin/env bash
# link_hp17.sh: items 1 + 2 definer links (RHP8-6). Census HEAD objects (census_cc, catalog flags) + each unit's HEAD v new objects;
# controls add a copy of one object. Also the owner's strict-leaf grade (RHP1-1). One sequential job.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF518
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
printf "007070d0\n007b7b60\n009ba900\n009ba6f0\n0099f690\n009ba650\n009e5170\n009baa90\n0040f7e0\n" > $A/work/cen_src.txt
FABLE_ROOT=$A/work/root_head python3 -I -B $A/tools/census_cc.py $A/work/census $A/work/cen_src.txt > $A/work/census.out 2>&1
C=$A/work/census; mkdir -p $A/work/plant $A/evidence/i1/link $A/evidence/i2/link
o() { ls $1/$2/wd/*/*/$2/$2.obj; }
H1=$(o $A/work/g_i1n/head 007275c0); N1=$(o $A/work/g_i1n/new 007275c0); H2=$(o $A/work/g_i1on/head 007086f0); N2=$(o $A/work/g_i1on/new 007086f0)
cp $H2 $A/work/plant/007086f0_head_copy.obj
O=$A/evidence/i1/link
timeout 900 python3 -I -B $A/tools/link_dups.py $O unit $C/007070d0.obj $C/007b7b60.obj $H1 $H2 -- $C/007070d0.obj $C/007b7b60.obj $N1 $N2 > $O/unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $O control $C/007070d0.obj $C/007b7b60.obj $N1 $N2 -- $C/007070d0.obj $C/007b7b60.obj $N1 $N2 $A/work/plant/007086f0_head_copy.obj > $O/control.txt 2>&1
H3=$(o $A/work/g_i2n/head 00816000); H4=$(o $A/work/g_i2n/head 00816150); N3=$(o $A/work/g_i2cn/new 00816000); N4=$(o $A/work/g_i2cn/new 00816150)
cp $N3 $A/work/plant/00816000_new_copy.obj
L2="$C/009ba900.obj $C/009ba6f0.obj $C/0099f690.obj $C/009ba650.obj $C/009e5170.obj $C/009baa90.obj $C/0040f7e0.obj"
O=$A/evidence/i2/link
timeout 900 python3 -I -B $A/tools/link_dups.py $O unit $L2 $H3 $H4 -- $L2 $N3 $N4 > $O/unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $O control $L2 $N3 $N4 -- $L2 $N3 $N4 $A/work/plant/00816000_new_copy.obj > $O/control.txt 2>&1
LANDVERIFY_STRICT_LEAF=1 STRICT=0 ROOTDIR=$A/work/root_new bash $A/tools/grade.sh $A/work/pay_i1o/new $A/work/g_i1o_sl/new 007086f0
LANDVERIFY_STRICT_LEAF=1 STRICT=0 ROOTDIR=$A/work/root_new bash $A/tools/grade.sh $A/work/pay_i1/new $A/work/g_i1_sl/new 007275c0
echo LINKDONE > $A/work/link.done
