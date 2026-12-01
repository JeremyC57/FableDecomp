#!/usr/bin/env bash
[ -e /tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/LANDING_IN_PROGRESS ] && { echo 'LANDING_IN_PROGRESS: refused'; exit 3; }
# job_final.sh: every HP31 row on fresh include mirrors, one job, sequential, each step under timeout 900; then the tracker runs.
A=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/wfh3/F570-1
export S=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; W=$A/work; E=$A/evidence/final; mkdir -p $E/objcmp $E/pk
OV=$A/HEADERS/rebuild/include; R=rebuild/src/compiled
ALL="00730580 00731170 007f4e80 007f4ed0 007f5050 00827850 00827860 0053d130 0053d140 0054db40 007b5010"
cat .git/refs/heads/FullDecomp > $W/f.head
src() { awk -F'\t' -v a=$1 'BEGIN{IGNORECASE=1} $0 ~ "Address = .?"a {f=1} f && /Source = /{gsub(/.*Source = .|.$/,""); print; exit}' rebuild/build_candidates.ps1; }
declare -A H; for a in $ALL; do H[$a]=$R/$(grep -A3 -i "Address = '$a'" rebuild/build_candidates.ps1 | grep -m1 " Source = " | sed "s/.*Source = '//; s/'.*//"); done
declare -A SH=( [00730580]='OnCreate' [00731170]='OnSerialise' [007f4e80]='OnCreate' [007f4ed0]='OnSerialise' [007f5050]='OnInitialActivate' [00827850]='DrawGetHeightMapSizeX' [00827860]='DrawGetHeightMapSizeY' [0053d130]='OnLeftClicked' [0053d140]='OnRightUnclicked' [0054db40]='OnRightUnclicked' [007b5010]='?Get@T@@QAE_NXZ|?HasFrameUpdate@CTCGuard@@UBE_NXZ' )
for a in $ALL; do echo "$a ${H[$a]}"; done > $W/f.sources
python3 -I -B $A/tools/mkinc.py $W/inc_head_f > $W/mkinc_head_f.log 2>&1
python3 -I -B $A/tools/mkinc.py $W/inc_new_f $OV > $W/mkinc_new_f.log 2>&1
python3 -I -B $A/tools/mkinc.py $W/inc_tok_f $OV token > $W/mkinc_tok_f.log 2>&1
INC=head_f bash $A/tools/mkroot.sh head_f >> $W/mkroot.log 2>&1; INC=new_f bash $A/tools/mkroot.sh new_f >> $W/mkroot.log 2>&1
for a in $ALL; do
  nl=$(grep -m1 '^// Leaf:' $A/rows/i1/$a.cpp | awk '{print $3}'); hl=$(awk -F'\t' -v a=$a '$1==a{print $2}' rebuild/oracles/self_symbols.tsv | tail -1)
  bash $A/tools/job_gsrc.sh fn $a $A/rows/i1/$a.cpp "$nl" $OV
  bash $A/tools/job_gsrc.sh fh $a ${H[$a]} "$hl"
done
HS=""; NS=""; for a in $ALL; do HS="$HS $a=${H[$a]}"; NS="$NS $a=$A/rows/i1/$a.cpp"; done
$A/tools/job_obj.sh $W/obj_fh - $HS
$A/tools/job_obj.sh $W/obj_fn $OV $NS
for a in $ALL; do
  nl=$(grep -m1 '^// Leaf:' $A/rows/i1/$a.cpp | awk '{print $3}'); hl=$(awk -F'\t' -v a=$a '$1==a{print $2}' rebuild/oracles/self_symbols.tsv | tail -1)
  timeout 900 python3 -I -B $A/tools/objcmp.py $W/obj_fh/$a.obj $W/obj_fn/$a.obj "${SH[$a]}" > $E/objcmp/$a.txt 2>&1
  timeout 900 python3 -I -B $A/tools/pk_all.py $W/obj_fh/$a.obj $a "--leaf=$hl" > $E/pk/pk_h_$a.txt 2>&1
  timeout 900 python3 -I -B $A/tools/pk_all.py $W/obj_fn/$a.obj $a "--leaf=$nl" > $E/pk/pk_n_$a.txt 2>&1
done
timeout 900 python3 -I -B $A/tools/drectve.py $(for a in $ALL; do echo $W/obj_fh/$a.obj $W/obj_fn/$a.obj; done) > $E/drectve.txt 2>&1
P=""; for a in $ALL; do P="$P $a=$A/rows/i1/$a.cpp"; done
timeout 900 python3 -I -B $A/tools/mkpair.py $W/pay_f $P > $W/mkpair_f.log 2>&1
ROOTDIR=$W/root_head_f bash $A/tools/grade.sh $W/pay_f/head $W/g_f/head $ALL
ROOTDIR=$W/root_new_f bash $A/tools/grade.sh $W/pay_f/new $W/g_f/new $ALL
STRICT=0 ROOTDIR=$W/root_head_f bash $A/tools/grade.sh $W/pay_f/head $W/g_f/head_ns 00731170 007f4ed0 007f4e80
STRICT=0 ROOTDIR=$W/root_new_f bash $A/tools/grade.sh $W/pay_f/new $W/g_f/new_ns 00731170 007f4ed0 007f4e80
HDRS="engine/CTCDoor.h engine/CTCStockItem.h engine/CMap.h engine/NUISystem_CMenuEntry.h engine/NUISystem_CFrontEndButton.h engine/CTCGuard.h"
timeout 900 python3 -I -B $A/tools/hclosure.py $W/inc_new_f $W/clos_f.txt $HDRS > $E/closure.log 2>&1
timeout 900 python3 -I -B $A/tools/equiv_check.py $W/inc_head_f $W/inc_new_f $E/equiv_real.tsv $W/clos_f.txt > $E/equiv_real.log 2>&1
timeout 900 python3 -I -B $A/tools/equiv_check.py $W/inc_head_f $W/inc_tok_f $E/equiv_tok.tsv $W/clos_f.txt > $E/equiv_tok.log 2>&1
$A/tools/job_obj.sh $W/obj_fsib - 00730c00=$R/00/73/CTCDoor_Open_00730c00.cpp 007310c0=$R/00/73/CTCDoor_UpdateOpenStatusTriggerTypeScript_007310c0.cpp 007f4fc0=$R/00/7f/CTCStockItem_GetShopTC_007f4fc0.cpp
K=$W/link_f; mkdir -p $K $W/plant_f; cp $W/obj_fn/00730580.obj $W/plant_f/plant_00730580.obj; cp $W/obj_fn/0053d130.obj $W/plant_f/plant_0053d130.obj
SIB="$W/obj_fsib/00730c00.obj $W/obj_fsib/007310c0.obj $W/obj_fsib/007f4fc0.obj"
HO=""; NO=""; for a in $ALL; do HO="$HO $W/obj_fh/$a.obj"; NO="$NO $W/obj_fn/$a.obj"; done
timeout 900 python3 -I -B $A/tools/link_dups.py $K unit $SIB $HO -- $SIB $NO > $E/link_unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $K control $SIB $NO -- $SIB $NO $W/plant_f/plant_00730580.obj $W/plant_f/plant_0053d130.obj > $E/link_control.txt 2>&1
echo COMPILES_DONE > $W/f.compiles
bash $A/tools/job_trk.sh base_f -
bash $A/tools/job_trk.sh u_ready $W/spec_ready.json
bash $A/tools/job_trk.sh u_all $W/spec_all.json
timeout 900 python3 -I -B $A/tools/trkdiff.py $W/trk/base_f/status/rec.json $W/trk/u_ready/status/rec.json $W/spec_ready.json $E/trkdiff_ready.tsv > $E/trkdiff_ready.txt 2>&1
timeout 900 python3 -I -B $A/tools/trkdiff.py $W/trk/base_f/status/rec.json $W/trk/u_all/status/rec.json $W/spec_all.json $E/trkdiff_all.tsv > $E/trkdiff_all.txt 2>&1
cat .git/refs/heads/FullDecomp > $W/f.head_end
echo JOBDONE > $W/f.done
