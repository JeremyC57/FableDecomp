#!/bin/bash
# rb.sh KDIR KITNAME [extra build args] : clean out/, prep on a clean tree (edits saved and restored), then build --headers (+HAND.tsv if present)
source /opt/fable_lane/p9_b6/env2; K=$1; N=$2; export FABLE_RB_CATEDITS=$K/CATEDITS.tsv; shift 2; cd $W || exit 1
git -C $W update-index --no-assume-unchanged rebuild/build_candidates.ps1
git -C $W add -A rebuild && git -C $W diff --cached > $K/edits.patch && git -C $W reset -q; git -C $W checkout -q -- rebuild; git -C $W clean -fdq -- rebuild/src rebuild/tests rebuild/include
rm -rf $K/out; python3 ${RB%.py}_b6.py prep $K/KIT.tsv $K/out --cache $FABLE_CENSUS_CACHE 2>&1 | tail -1
git -C $W apply $K/edits.patch || { echo REAPPLY_FAILED; exit 2; }
[ -f $K/CATEDITS.tsv ] && { python3 $S/p9_b6/tools/catapply.py $K/CATEDITS.tsv || exit 2; git -C $W update-index --assume-unchanged rebuild/build_candidates.ps1; }   # catalog edits (as B_LOGICERROR_1); the kit books them in CATALOG_EDITS.tsv
H=""; [ -f $K/HAND.tsv ] && H="--hand $K/HAND.tsv"
nice -n 10 flock /opt/fable_lane/orphan2.lock python3 ${RB%.py}_b6.py build $K/KIT.tsv $K/out --cache $FABLE_CENSUS_CACHE --kit-id $N --headers $H "$@" > $K/build.log 2>&1
tail -1 $K/build.log; cut -c1-260 $K/out/LEFT.tsv | tail -n +2
git -C $W add -A rebuild && git -C $W diff --cached > $K/edits_after.patch && git -C $W reset -q; cmp -s $K/edits.patch $K/edits_after.patch || echo "NOTE: build reverted something (edits_after.patch differs)"
