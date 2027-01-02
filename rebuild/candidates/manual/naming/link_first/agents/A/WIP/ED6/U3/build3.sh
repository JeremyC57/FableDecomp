#!/bin/bash
# build3.sh KIT : keep/ED2/build.sh with the catalog lines on a local commit that is taken back right after (never pushed), as keep/ED7/build.sh
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED2.env; cd $W; K=$1; B=$(find tools/decomp_pipeline/linux_lane/lane_tools -name respell_batch.py); D=$L/kit_$K; P=$D/edits.patch
bash $KEEP/restore.sh; [ -z "$(git status --porcelain -- rebuild)" ] || { echo "BUILD $K STOP: tree not clean"; exit 1; }
rm -rf "${KITS:?}/${K:?}"; nice -n 10 python3 $B prep $D/$K.tsv $KITS/$K 2>&1 | tail -1; git apply --whitespace=nowarn $P || { echo "BUILD $K STOP: patch"; exit 1; }
P1=rebuild/build_candidates.ps1; H0=$(git rev-parse HEAD); [ -s $D/CATALOG_EDITS.tsv ] && { bash $S/keep/ED6/ce.sh $K || { echo "BUILD $K STOP: catalog"; exit 1; }; git -c user.name=ED6 -c user.email=ed6@localhost commit -q -m "local: catalog lines for the builder run, never pushed" --only $P1 || { echo "BUILD $K STOP: local commit"; exit 1; }; }
h=; [ -s $D/HAND.tsv ] && h="--hand $D/HAND.tsv"; [ -s $D/MODEL.tsv ] && h="$h --model $D/MODEL.tsv"
grep -q '^+++ b/rebuild/include/' $P && h="$h --headers"
[ -s $D/PK_DEBT.tsv ] && h="$h --pk-debt $D/PK_DEBT.tsv"
[ -d $D/harmless ] && h="$h --harmless $D/harmless"
nice -n 10 timeout 5400 python3 $B build $D/$K.tsv $KITS/$K $h --kit-id $K 2>&1 | tail -14
[ "$(git rev-parse HEAD)" = "$H0" ] || { git diff --name-only $H0 HEAD; git reset -q --soft $H0; git restore -q --staged $P1; }; echo "head again $(git rev-parse --short HEAD), staged: $(git diff --cached --name-only | wc -l)"
cut -c1-300 $KITS/$K/LEFT.tsv; cut -c1-160 $KITS/$K/FINDINGS.tsv; echo "BUILD $K END"
