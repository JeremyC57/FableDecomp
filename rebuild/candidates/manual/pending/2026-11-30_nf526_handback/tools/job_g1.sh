#!/usr/bin/env bash
# job_g1.sh: A1 + A3 gates, sequential (one VC7.1 job at a time): include mirror + root (no header edited: root_head both sides), payloads,
# strict vland HEAD v new, objcmp HEAD v new, extra HEAD objects, definer link (evidence/link/EXPECT_link.txt stated first) + control.
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; A=$S/w22/agentNF526; W=$A/work; R=rebuild/src/compiled
[ -d $W/inc_head ] || timeout 900 python3 -I -B $A/hptools/mkinc.py $W/inc_head > $W/mkinc_head.log 2>&1
[ -d $W/root_head ] || bash $A/hptools/mkroot.sh head > $W/mkroot.log 2>&1
ROWS="$(cat $A/batches/A1/rows.txt $A/batches/A3/rows.txt | tr '\n' ' ')"
P=""; for b in A1 A3; do for a in $(cat $A/batches/$b/rows.txt); do P="$P $a=$A/batches/$b/rows/$a.cpp"; done; done
timeout 900 python3 -I -B $A/hptools/mkpair.py $W/pay $P > $W/mkpair.log 2>&1
ROOTDIR=$W/root_head bash $A/hptools/grade.sh $W/pay/head $W/g/head $ROWS
ROOTDIR=$W/root_head bash $A/hptools/grade.sh $W/pay/new $W/g/new $ROWS
mkdir -p $A/evidence/objcmp
for b in A1 A3; do for a in $(cat $A/batches/$b/rows.txt); do g=$(grep -m1 '^// Leaf:' $A/batches/$b/rows/$a.cpp | awk '{print $3}')
  timeout 900 python3 -I -B $A/hptools/objcmp.py $W/obj_h/$a.obj $W/obj_n/$a.obj "$g" > $A/evidence/objcmp/$a.txt 2>&1; done; done
mkdir -p $W/obj_x
for a in 004e0d7e 00443190 0043b570; do s=$(ls $R/*/*/*_$a.cpp | head -1); timeout 900 python3 -I -B $A/hptools/ccl.py $s $W/obj_x/$a.obj > $W/obj_x/$a.log 2>&1; done
K=$A/evidence/link; mkdir -p $W/plant; cp $W/obj_n/0046f483.obj $W/plant/plant_0046f483.obj
X="$(ls $W/obj_w/0046ee2d.obj $W/obj_w/0046f1b4.obj $W/obj_w/0046f6dc.obj $W/obj_w/00477cd2.obj $W/obj_w/004784b3.obj $W/obj_w/004de8c2.obj $W/obj_x/*.obj | tr '\n' ' ')"
H=""; N=""; for a in $ROWS; do H="$H $W/obj_h/$a.obj"; N="$N $W/obj_n/$a.obj"; done
timeout 900 python3 -I -B $A/hptools/link_dups.py $K unit $X $H -- $X $N > $K/unit.txt 2>&1
timeout 900 python3 -I -B $A/hptools/link_dups.py $K control $X $N -- $X $N $W/plant/plant_0046f483.obj > $K/control.txt 2>&1
echo JOBDONE > $W/g1.done
