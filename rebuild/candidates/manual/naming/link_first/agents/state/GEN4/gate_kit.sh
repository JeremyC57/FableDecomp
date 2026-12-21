#!/bin/bash
# gate_kit.sh KIT : copy of gen2/gate_pilot2.sh, parametrized on the kit name (GEN3). Stages the kit in the worktree's pending/, gates,
# then copies the scrubbed gate log, GATED_AT and the respell kit tsv into the kit's logs/ (GEN_PILOT_2 pattern).
K=$1; S=$S
source $S/gen4/env.sh
cd $W
KD=$S/codex_review/kits/$K; P=$W/rebuild/candidates/manual/pending/$K
rm -rf $P; mkdir -p $(dirname $P); cp -r $KD $P
mkdir -p $S/gen4/gate
G=$(git rev-parse --short=10 HEAD)
{ echo "FABLE_ROOT=$W GATED_AT=$G"; nice -n 10 bash $S/gate_slot.sh bash $P/land_check.sh $S/gen4/gate/$K; } > $S/gen4/gate_$K.log 2>&1
rc=$?; echo GATE_EXIT $rc >> $S/gen4/gate_$K.log
mkdir -p $KD/logs
sed "s#$S#\$S#g" $S/gen4/gate_$K.log | grep -v '^GATE_EXIT' > $KD/logs/land_check.log
echo $G > $KD/logs/GATED_AT.txt
cp $S/gen4/kitwork/$K/$K.tsv $KD/logs/$K.tsv
