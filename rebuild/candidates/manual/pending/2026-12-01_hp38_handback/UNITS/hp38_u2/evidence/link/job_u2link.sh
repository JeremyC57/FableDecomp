#!/usr/bin/env bash
[ -e /tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/LANDING_IN_PROGRESS ] && { echo 'LANDING_IN_PROGRESS: refused'; exit 3; }
# job_u2link.sh: RHP8-6 definer link for hp38_u2. The unit gains pick-any ??_GCFlammableDef@@UAEPAXI@Z, the // Leaf: self of landed
# 0x004E2869 (the only rec-dump row whose self is one of the gained symbols). Compile HEAD 0x004E2869 (no overlay), then link
# {0x004E2869 HEAD, 0x004E284B HEAD} v {0x004E2869 HEAD, 0x004E284B new}; control = new set + a planted second copy of the new
# 0x004E284B object. Expected, stated before the run (R504-8): added 0 (both ??_G definitions are COMDAT pick-any if 0x004E2869's is,
# which llvm-nm checks below); control added exactly 1, ??0CFlammableDef@@QAE@XZ.
export S=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset FABLE_HDR_OVERLAY TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; A=$S/w22/agentHP38; W=$A/work; cd /home/user/FableDecomp
bash $A/tools/job_obj.sh $W/link_u2ext - 004e2869=$(ls rebuild/src/compiled/00/4e/*_004e2869.cpp)
L=$W/link_u2; mkdir -p $L/plant; H=$(find $W/vl_u1_head_ns -name 004e284b.obj); N=$(find $W/vl_u1_new_ns -name 004e284b.obj)
cp $N $L/plant/plant_004e284b.obj; C=$W/link_u2ext/004e2869.obj
llvm-objdump -t $C | grep -E 'FlammableDef|DefPointeeBase' > $L/nm_004e2869.txt
timeout 900 python3 -I -B $A/tools/link_dups.py $L unit $C $H -- $C $N > $L/unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $L control $C $N -- $C $N $L/plant/plant_004e284b.obj > $L/control.txt 2>&1
timeout 900 python3 tools/decomp_pipeline/linux_lane/lane_tools/pk_all/pk_all.py $C 004e2869 '--leaf=??_GCFlammableDef@@UAEPAXI@Z' --tsv --merge-anon --fold-eg > $L/pk_004e2869.tsv 2>&1
echo JOBDONE > $L/done
