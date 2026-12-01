#!/usr/bin/env bash
[ -e /tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/LANDING_IN_PROGRESS ] && { echo 'LANDING_IN_PROGRESS: refused'; exit 3; }
# job_p2.sh: CMap DrawGetHeightMapSizeX / Y: probe, objects, objcmp, pk, include trees v2 (CTCDoor + CTCStockItem + CMap), strict vland, closure /
# equiv (CMap.h), definer link. Sequential, each step under timeout 900.
A=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/wfh3/F570-1
export S=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; W=$A/work; R=rebuild/src/compiled; E=$A/evidence/i1
OV=$A/HEADERS/rebuild/include; B="00827850 00827860"
cat .git/refs/heads/FullDecomp > $W/p2.head
declare -A H=( [00827850]=$R/00/82/CMap_DrawGetHeightMapSizeX_00827850.cpp [00827860]=$R/00/82/CMap_DrawGetHeightMapSizeY_00827860.cpp )
for a in $B; do
  bash $A/tools/job_gsrc.sh p1n $a $A/rows/i1/$a.cpp "$(grep -m1 '^// Leaf:' $A/rows/i1/$a.cpp | awk '{print $3}')" $OV
  bash $A/tools/job_gsrc.sh p1h $a ${H[$a]} "$(awk -F'\t' -v a=$a '$1==a{print $2}' rebuild/oracles/self_symbols.tsv | tail -1)"
done
$A/tools/job_obj.sh $W/obj_p1h - 00827850=${H[00827850]} 00827860=${H[00827860]}
$A/tools/job_obj.sh $W/obj_p1n $OV 00827850=$A/rows/i1/00827850.cpp 00827860=$A/rows/i1/00827860.cpp
for a in $B; do
  nl=$(grep -m1 '^// Leaf:' $A/rows/i1/$a.cpp | awk '{print $3}'); hl=$(awk -F'\t' -v a=$a '$1==a{print $2}' rebuild/oracles/self_symbols.tsv | tail -1)
  timeout 900 python3 -I -B $A/tools/objcmp.py $W/obj_p1h/$a.obj $W/obj_p1n/$a.obj DrawGetHeightMapSize > $E/objcmp/$a.txt 2>&1
  timeout 900 python3 -I -B $A/tools/pk_all.py $W/obj_p1h/$a.obj $a "--leaf=$hl" > $E/pk/pk_h_$a.txt 2>&1
  timeout 900 python3 -I -B $A/tools/pk_all.py $W/obj_p1n/$a.obj $a "--leaf=$nl" > $E/pk/pk_n_$a.txt 2>&1
done
[ -e $W/inc_new2 ] || python3 -I -B $A/tools/mkinc.py $W/inc_new2 $OV > $W/mkinc_new2.log 2>&1
[ -e $W/inc_tok2 ] || python3 -I -B $A/tools/mkinc.py $W/inc_tok2 $OV token > $W/mkinc_tok2.log 2>&1
INC=new2 bash $A/tools/mkroot.sh new2 >> $W/mkroot.log 2>&1
timeout 900 python3 -I -B $A/tools/mkpair.py $W/pay_p2 00827850=$A/rows/i1/00827850.cpp 00827860=$A/rows/i1/00827860.cpp > $W/mkpair_p2.log 2>&1
ROOTDIR=$W/root_head bash $A/tools/grade.sh $W/pay_p2/head $W/g_p2/head $B
ROOTDIR=$W/root_new2 bash $A/tools/grade.sh $W/pay_p2/new $W/g_p2/new $B
timeout 900 python3 -I -B $A/tools/hclosure.py $W/inc_new2 $W/clos_p2.txt engine/CMap.h > $E/closure_cmap.log 2>&1
timeout 900 python3 -I -B $A/tools/equiv_check.py $W/inc_head $W/inc_new2 $E/equiv_real_cmap.tsv $W/clos_p2.txt > $E/equiv_real_cmap.log 2>&1
timeout 900 python3 -I -B $A/tools/equiv_check.py $W/inc_head $W/inc_tok2 $E/equiv_tok_cmap.tsv $W/clos_p2.txt > $E/equiv_tok_cmap.log 2>&1
K=$W/link_p2; mkdir -p $K; cp $W/obj_p1n/00827850.obj $W/plant/plant_00827850.obj
timeout 900 python3 -I -B $A/tools/link_dups.py $K unit $W/obj_p1h/00827850.obj $W/obj_p1h/00827860.obj -- $W/obj_p1n/00827850.obj $W/obj_p1n/00827860.obj > $E/link_unit_cmap.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $K control $W/obj_p1n/00827850.obj $W/obj_p1n/00827860.obj -- $W/obj_p1n/00827850.obj $W/obj_p1n/00827860.obj $W/plant/plant_00827850.obj > $E/link_control_cmap.txt 2>&1
echo JOBDONE > $W/p2.done
