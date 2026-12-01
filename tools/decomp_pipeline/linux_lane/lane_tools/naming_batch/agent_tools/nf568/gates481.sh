#!/usr/bin/env bash
# gates481.sh <batch>: after runpair481 + gate438 (objgate): pk (pkgate438), target definer objects (HEAD self rows of the renames'
# targets that are landed rows: lock as NF481, defobj.py, release unless the target is a row of one of our batches), /FORCE link
# (linkgate438), xrcheck438. Definers come from predef481.sh (run it in an EARLIER call: precheck + lock). Writes work/{pk,lk,xr}_<b>.out and work/gates_<b>.done. Launch with nohup.
source /tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/agentNF568/tools/guard568.sh
: ${S:?}; W=$S/w22/agentNF568; b=$1; cd $W
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1
LOCK=/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/lock.sh
timeout 900 python3 tools/pkgate438.py $b $b > work/pk_$b.out 2>&1
defs=$(cat work/${b}_defs.txt 2>/dev/null)
[ -n "$defs" ] && timeout 900 python3 tools/defobj.py $defs > work/defobj_$b.out 2>&1
for t in $(cat work/${b}_defgot.txt 2>/dev/null); do grep -qx $t batches/*/rows.txt 2>/dev/null || bash $LOCK NF568 $t release > /dev/null; done
timeout 900 python3 tools/linkgate438.py $b $b $defs > work/lk_$b.out 2>&1
timeout 900 python3 tools/xrcheck438.py $b > work/xr_$b.out 2>&1
echo done > work/gates_$b.done
