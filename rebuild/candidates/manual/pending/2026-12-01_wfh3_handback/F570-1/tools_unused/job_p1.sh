#!/usr/bin/env bash
[ -e /tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/LANDING_IN_PROGRESS ] && { echo 'LANDING_IN_PROGRESS: refused'; exit 3; }
# job_p1.sh: item 1 batch A probes (CTCDoor / CTCStockItem), sequential, each grade under timeout 900 (job_gsrc / job_obj).
A=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/wfh3/F570-1
export S=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; W=$A/work; R=rebuild/src/compiled
OV=$A/HEADERS/rebuild/include
cat .git/refs/heads/FullDecomp > $W/p1.head
declare -A H=( [00730580]=$R/00/73/CTCDoor_OnCreate_00730580.cpp [00731170]=$R/00/73/CTCDoor_OnSerialise_00731170.cpp [007f4e80]=$R/00/7f/CTCStockItem_OnCreate_007f4e80.cpp [007f4ed0]=$R/00/7f/CTCStockItem_OnSerialise_007f4ed0.cpp [007f5050]=$R/00/7f/CTCStockItem_OnInitialActivate_007f5050.cpp )
for a in ${ROWS:-00730580 00731170 007f4e80 007f4ed0 007f5050}; do
  g=$(grep -m1 '^// Leaf:' $A/rows/i1/$a.cpp | awk '{print $3}')
  bash $A/tools/job_gsrc.sh p1n $a $A/rows/i1/$a.cpp "$g" $OV
done
HS=""; NS=""; for a in ${ROWS:-00730580 00731170 007f4e80 007f4ed0 007f5050}; do HS="$HS $a=${H[$a]}"; NS="$NS $a=$A/rows/i1/$a.cpp"; done
$A/tools/job_obj.sh $W/obj_p1h - $HS
$A/tools/job_obj.sh $W/obj_p1n $OV $NS
echo JOBDONE > $W/p1.done
