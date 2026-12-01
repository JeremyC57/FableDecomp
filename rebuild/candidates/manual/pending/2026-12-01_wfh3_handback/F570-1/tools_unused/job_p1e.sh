#!/usr/bin/env bash
[ -e /tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/LANDING_IN_PROGRESS ] && { echo 'LANDING_IN_PROGRESS: refused'; exit 3; }
# job_p1e.sh: includer closure + equiv (real and token) for the two HP31 headers; then the definer link and census objects. Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/wfh3/F570-1
export S=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; W=$A/work; E=$A/evidence/i1
cat .git/refs/heads/FullDecomp > $W/p1e.head
timeout 900 python3 -I -B $A/tools/hclosure.py $W/inc_new $W/clos_p1.txt engine/CTCDoor.h engine/CTCStockItem.h > $E/closure.log 2>&1
timeout 900 python3 -I -B $A/tools/equiv_check.py $W/inc_head $W/inc_new $E/equiv_real.tsv $W/clos_p1.txt > $E/equiv_real.log 2>&1
timeout 900 python3 -I -B $A/tools/equiv_check.py $W/inc_head $W/inc_tok $E/equiv_tok.tsv $W/clos_p1.txt > $E/equiv_tok.log 2>&1
R=rebuild/src/compiled
$A/tools/job_obj.sh $W/obj_sib - 00730c00=$R/00/73/CTCDoor_Open_00730c00.cpp 007310c0=$R/00/73/CTCDoor_UpdateOpenStatusTriggerTypeScript_007310c0.cpp 007f4fc0=$R/00/7f/CTCStockItem_GetShopTC_007f4fc0.cpp
K=$W/link_p1; mkdir -p $K $W/plant; cp $W/obj_p1n/00730580.obj $W/plant/plant_00730580.obj
SIB="$W/obj_sib/00730c00.obj $W/obj_sib/007310c0.obj $W/obj_sib/007f4fc0.obj"
H=""; N=""; for a in 00730580 00731170 007f4e80 007f4ed0 007f5050; do H="$H $W/obj_p1h/$a.obj"; N="$N $W/obj_p1n/$a.obj"; done
timeout 900 python3 -I -B $A/tools/link_dups.py $K unit $SIB $H -- $SIB $N > $E/link_unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $K control $SIB $N -- $SIB $N $W/plant/plant_00730580.obj > $E/link_control.txt 2>&1
echo JOBDONE > $W/p1e.done
