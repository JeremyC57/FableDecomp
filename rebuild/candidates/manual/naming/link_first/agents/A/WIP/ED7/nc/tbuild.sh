#!/bin/bash
# trial build of C_NCURE_14 on the flag commit $BASE, without 00bb1760: tables, proofs and objects for the checks. Not the final kit. Kit folder $N/kits/C_NCURE_14
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED7.env; cd $W; N=$L/nc; K=C_NCURE_14; export KITS=$N/kits; B=tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py
bash $KEEP/restore.sh; [ -z "$(git status --porcelain -- rebuild)" ] || { echo "STOP: tree not clean"; exit 1; }
git checkout -q --detach $BASE || exit 1; echo "on $(git rev-parse HEAD)"; rm -rf "${KITS:?}/${K:?}"; date +%T; nice -n 10 python3 $B prep $N/tkit/$K.tsv $KITS/$K 2>&1 | tail -3; date +%T; git apply --whitespace=nowarn $N/trial.patch || { echo "STOP: patch"; exit 1; }
nice -n 10 timeout 5400 python3 $B build $N/tkit/$K.tsv $KITS/$K --hand $N/tkit/HAND.tsv --headers --kit-id $K 2>&1 | tail -80; date +%T; cut -c1-300 $KITS/$K/LEFT.tsv; cut -c1-200 $KITS/$K/FINDINGS.tsv; echo "TBUILD END"
