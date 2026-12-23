#!/bin/bash
# rb.sh KDIR KITNAME [extra build args] : clean out/, prep on a clean tree (edits saved and restored), then build --headers (+HAND.tsv if present)
source LANEROOT/p9_b7/env2; K=$1; N=$2; shift 2; cd $W || exit 1
git -C $W add -A rebuild && git -C $W diff --cached > $K/edits.patch && git -C $W reset -q; git -C $W checkout -q -- rebuild; git -C $W clean -fdq -- rebuild/src rebuild/tests rebuild/include
rm -rf $K/out; python3 $RB prep $K/KIT.tsv $K/out --cache $S/p9_b7/census/cache 2>&1 | tail -1
git -C $W apply $K/edits.patch || { echo REAPPLY_FAILED; exit 2; }
H=""; [ -f $K/HAND.tsv ] && H="--hand $K/HAND.tsv"
flock LANEROOT/orphan2.lock nice -n 10 python3 ${BUILDER:-$RB} build $K/KIT.tsv $K/out --kit-id $N --cache $S/p9_b7/census/cache --headers $H "$@" > $K/build.log 2>&1
sed -n "/^build:/,\$p" $K/build.log | tr "\n" " "; echo; cut -c1-260 $K/out/LEFT.tsv | tail -n +2
git -C $W add -A rebuild && git -C $W diff --cached > $K/edits_after.patch && git -C $W reset -q; cmp -s $K/edits.patch $K/edits_after.patch || echo "NOTE: build reverted something (edits_after.patch differs)"
