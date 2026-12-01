#!/usr/bin/env bash
[ -e /tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/LANDING_IN_PROGRESS ] && { echo 'LANDING_IN_PROGRESS: refused'; exit 3; }
# job_fix5010.sh: 0x007B5010 second probe (the row now includes engine/ETCInterfaceType.h for TCI_GUARD, as the header's other includers do):
# grade_src, object, objcmp, pk, drectve, strict vland HEAD v new, definer link (the full final set with the fixed object). Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/wfh3/F570-1
export S=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; W=$A/work; E=$A/evidence/final; OV=$A/HEADERS/rebuild/include
a=007b5010; nl='?HasFrameUpdate@CTCGuard@@UBE_NXZ'; hl='?Get@T@@QAE_NXZ'
cat .git/refs/heads/FullDecomp > $W/fix5010.head
bash $A/tools/job_gsrc.sh fn2 $a $A/rows/i1/$a.cpp "$nl" $OV
$A/tools/job_obj.sh $W/obj_fn2 $OV $a=$A/rows/i1/$a.cpp
cp $W/obj_fn2/$a.obj $W/obj_fn/$a.obj
timeout 900 python3 -I -B $A/tools/objcmp.py $W/obj_fh/$a.obj $W/obj_fn/$a.obj "$hl|$nl" > $E/objcmp/$a.txt 2>&1
timeout 900 python3 -I -B $A/tools/pk_all.py $W/obj_fn/$a.obj $a "--leaf=$nl" > $E/pk/pk_n_$a.txt 2>&1
timeout 900 python3 -I -B $A/tools/drectve.py $W/obj_fh/$a.obj $W/obj_fn/$a.obj > $E/drectve_$a.txt 2>&1
timeout 900 python3 -I -B $A/tools/mkpair.py $W/pay_f2 $a=$A/rows/i1/$a.cpp > $W/mkpair_f2.log 2>&1
ROOTDIR=$W/root_new_f bash $A/tools/grade.sh $W/pay_f2/new $W/g_f/new2 $a
R=rebuild/src/compiled; ALL="00730580 00731170 007f4e80 007f4ed0 007f5050 00827850 00827860 0053d130 0053d140 0054db40 007b5010"
K=$W/link_f2; mkdir -p $K
SIB="$W/obj_fsib/00730c00.obj $W/obj_fsib/007310c0.obj $W/obj_fsib/007f4fc0.obj"
HO=""; NO=""; for b in $ALL; do HO="$HO $W/obj_fh/$b.obj"; NO="$NO $W/obj_fn/$b.obj"; done
timeout 900 python3 -I -B $A/tools/link_dups.py $K unit $SIB $HO -- $SIB $NO > $E/link_unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $K control $SIB $NO -- $SIB $NO $W/plant_f/plant_00730580.obj $W/plant_f/plant_0053d130.obj > $E/link_control.txt 2>&1
echo JOBDONE > $W/fix5010.done
