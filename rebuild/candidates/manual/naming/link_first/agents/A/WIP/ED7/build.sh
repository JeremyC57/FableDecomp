#!/bin/bash
# build.sh KIT PATCH [respell_batch options...] : fresh kit folder, prep, the patch, build. Inputs $L/kit_KIT/KIT.tsv, HAND.tsv, MODEL.tsv. Then run finish.sh KIT.
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED7.env; cd $W; K=$1; P=$2; shift 2; B=$(find tools/decomp_pipeline/linux_lane/lane_tools -name respell_batch.py); D=$L/kit_$K
bash $KEEP/restore.sh; [ -z "$(git status --porcelain -- rebuild)" ] || { echo "BUILD $K STOP: tree not clean"; exit 1; }
rm -rf "${KITS:?}/${K:?}"; nice -n 10 python3 $B prep $D/$K.tsv $KITS/$K 2>&1 | tail -1; git apply --whitespace=nowarn $P || { echo "BUILD $K STOP: patch"; exit 1; }
P1=rebuild/build_candidates.ps1; [ -s $D/CATALOG_EDITS.tsv ] && { bash $KEEP/ce.sh $K || { echo "BUILD $K STOP: catalog"; exit 1; }; git update-index --assume-unchanged $P1; }   # as mk_cx1.sh and ED1/NE4 run_kit.sh: the builder compiles with the catalog's flags; the gate applies the same lines at step 1b
h=; [ -s $D/HAND.tsv ] && h="--hand $D/HAND.tsv"; [ -s $D/MODEL.tsv ] && h="$h --model $D/MODEL.tsv"
nice -n 10 timeout 5400 python3 $B build $D/$K.tsv $KITS/$K $h "$@" 2>&1 | tail -12; git update-index --no-assume-unchanged $P1; cut -c1-300 $KITS/$K/LEFT.tsv; cut -c1-160 $KITS/$K/FINDINGS.tsv; echo "BUILD $K END"
