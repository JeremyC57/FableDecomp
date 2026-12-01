#!/usr/bin/env bash
export S=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset FABLE_HDR_OVERLAY TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; A=$S/w22/agentHP37; cd /home/user/FableDecomp
L=$A/work/link_u6; C="$(ls $L/ext/*.obj)"; H="$(ls $L/objs_h/*.obj)"; N="$(ls $L/objs_n/*.obj)"
timeout 900 python3 -I -B $A/tools/link_dups.py $L unit $C $H -- $C $N > $L/unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $L control $C $N -- $C $N $L/plant/plant_00932990.obj > $L/control.txt 2>&1
echo JOBDONE > $L/done
