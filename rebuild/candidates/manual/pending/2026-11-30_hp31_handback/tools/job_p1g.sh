#!/usr/bin/env bash
# job_p1g.sh: item 1 batch A, HEAD grade_src + objcmp HEAD v new + pk_all --leaf both sides. Sequential, timeout 900 each.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP31
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; W=$A/work; R=rebuild/src/compiled
declare -A H=( [00730580]=$R/00/73/CTCDoor_OnCreate_00730580.cpp [00731170]=$R/00/73/CTCDoor_OnSerialise_00731170.cpp [007f4e80]=$R/00/7f/CTCStockItem_OnCreate_007f4e80.cpp [007f4ed0]=$R/00/7f/CTCStockItem_OnSerialise_007f4ed0.cpp [007f5050]=$R/00/7f/CTCStockItem_OnInitialActivate_007f5050.cpp )
declare -A SH=( [00730580]=OnCreate [00731170]=OnSerialise [007f4e80]=OnCreate [007f4ed0]=OnSerialise [007f5050]=OnInitialActivate )
mkdir -p $A/evidence/i1/objcmp $A/evidence/i1/pk
for a in 00730580 00731170 007f4e80 007f4ed0 007f5050; do
  hl=$(awk -F'\t' -v a=$a '$1==a{print $2}' rebuild/oracles/self_symbols.tsv | tail -1)
  bash $A/tools/job_gsrc.sh p1h $a ${H[$a]} "$hl"
  nl=$(grep -m1 '^// Leaf:' $A/rows/i1/$a.cpp | awk '{print $3}')
  timeout 900 python3 -I -B $A/tools/objcmp.py $W/obj_p1h/$a.obj $W/obj_p1n/$a.obj "${SH[$a]}" > $A/evidence/i1/objcmp/$a.txt 2>&1
  timeout 900 python3 -I -B $A/tools/pk_all.py $W/obj_p1h/$a.obj $a "--leaf=$hl" > $A/evidence/i1/pk/pk_h_$a.txt 2>&1
  timeout 900 python3 -I -B $A/tools/pk_all.py $W/obj_p1n/$a.obj $a "--leaf=$nl" > $A/evidence/i1/pk/pk_n_$a.txt 2>&1
done
echo JOBDONE > $W/p1g.done
