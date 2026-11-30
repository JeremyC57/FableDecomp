#!/usr/bin/env bash
# vtc3.sh <NNN>: HP27 item 3, one census batch (<= 200 rows, compile-only, no lock): HEAD census objects (catalog flags; FABLE_ROOT =
# root_head, the per-entry HEAD include mirror) of work/i3/batch_<NNN>, then the adopted slot reader (witness501s slots_obj, tag i3) over
# them, then the batch's objects are cleaned (clean.py) to keep work/ small. One job; per-row timeout 900 inside census_cc.py.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP29
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1 RV_A=$A/rv W501_OWNER=HP29 W501_COMPILE_ONLY=1; cd /home/user/FableDecomp
n=$1; C=$A/work/i3/obj_$n; mkdir -p $C
FABLE_ROOT=$A/work/root_head python3 -I -B $A/tools/census_cc.py $C $A/work/i3/batch_$n > $A/work/i3/cen_$n.out 2>&1
timeout 900 python3 -I -B $A/tools/witness501s.py slots_obj i3 $C $A/work/i3/batch_$n > $A/work/i3/slots_$n.out 2>&1
python3 -I -B /home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py $A $C/*.obj > $A/work/i3/clean_$n.out 2>&1
echo JOBDONE > $A/work/i3/b_$n.done
