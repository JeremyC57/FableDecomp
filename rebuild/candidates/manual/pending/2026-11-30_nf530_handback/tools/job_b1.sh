#!/usr/bin/env bash
# job_b1.sh: NF530 item 1 (0x004784E4) gates, sequential: include mirror + root (no header edit, root_head both sides), payloads, strict vland
# HEAD v new, HEAD / new / witness objects, objcmp, pk_all --leaf, witness 0x00478512 slots, definer link + planted control.
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; A=$S/w22/agentNF530; W=$A/work; R=rebuild/src/compiled
B=$A/batches/B1; E=$B/evidence; mkdir -p $E/vland $E/objcmp $E/pk $E/link $E/slots
[ -d $W/inc_head ] || timeout 900 python3 -I -B $A/hptools/mkinc.py $W/inc_head > $W/mkinc_head.log 2>&1
[ -d $W/root_head ] || bash $A/hptools/mkroot.sh head > $W/mkroot.log 2>&1
a=004784e4; HS=$R/00/47/CAppearanceModifierScalingDef_Transfer_004784e4.cpp
timeout 900 python3 -I -B $A/hptools/mkpair.py $W/pay1 $a=$B/rows/$a.cpp > $W/mkpair1.log 2>&1
ROOTDIR=$W/root_head bash $A/hptools/grade.sh $W/pay1/head $W/g1/head $a
ROOTDIR=$W/root_head bash $A/hptools/grade.sh $W/pay1/new $W/g1/new $a
bash $A/hptools/job_obj.sh $W/obj1_h - $a=$HS
bash $A/hptools/job_obj.sh $W/obj1_n - $a=$B/rows/$a.cpp
WS=$(ls $R/00/47/*_00478512.cpp); bash $A/hptools/job_obj.sh $W/obj1_w - 00478512=$WS
for x in 0047a08c 00478533 004784b3 0047852e 004784e0; do bash $A/hptools/job_obj.sh $W/obj1_x - $x=$(ls $R/*/*/*_$x.cpp | head -1); done
g='?Transfer@CAppearanceModifierScalingDef@@UAEXAAVCPersistContext@@@Z'; gh='?CAppearanceModifierScalingDef_Transfer@@YIXPAVCVillagerInteractionsDef@@PAXPAVCPersistContext@@@Z'
timeout 900 python3 -I -B $A/hptools/objcmp.py $W/obj1_h/$a.obj $W/obj1_n/$a.obj "$g" > $E/objcmp/$a.txt 2>&1
timeout 900 python3 -I -B $A/hptools/pk_all.py $W/obj1_n/$a.obj $a "--leaf=$g" > $E/pk/pk_n_$a.txt 2>&1
timeout 900 python3 -I -B $A/hptools/pk_all.py $W/obj1_h/$a.obj $a "--leaf=$gh" > $E/pk/pk_h_$a.txt 2>&1
echo 00478512 > $W/cen1_w.txt; for x in 0047a08c 00478533 004784b3 0047852e 004784e0; do echo $x >> $W/cen1_x.txt; done
RV_A=$A/rv W501_OWNER=NF530 W501_COMPILE_ONLY=1 timeout 900 python3 -I -B $A/hptools/witness501s.py slots_obj cen1_w $W/obj1_w $W/cen1_w.txt > $E/slots/slots_cen1_w.log 2>&1
RV_A=$A/rv W501_OWNER=NF530 W501_COMPILE_ONLY=1 timeout 900 python3 -I -B $A/hptools/witness501s.py slots_obj cen1_x $W/obj1_x $W/cen1_x.txt > $E/slots/slots_cen1_x.log 2>&1
mkdir -p $W/plant1; cp $W/obj1_n/$a.obj $W/plant1/plant_$a.obj
X="$W/obj1_w/00478512.obj $(ls $W/obj1_x/*.obj | tr '\n' ' ')"
timeout 900 python3 -I -B $A/hptools/link_dups.py $E/link unit $X $W/obj1_h/$a.obj -- $X $W/obj1_n/$a.obj > $E/link/unit.txt 2>&1
timeout 900 python3 -I -B $A/hptools/link_dups.py $E/link control $X $W/obj1_n/$a.obj -- $X $W/obj1_n/$a.obj $W/plant1/plant_$a.obj > $E/link/control.txt 2>&1
echo JOBDONE > $W/b1.done
