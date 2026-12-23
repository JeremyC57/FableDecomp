#!/bin/bash
# pre.sh KIT : land_check pre-check (LAND_PRE=1) on a clean current tree; log -> <kit>/logs/precheck.log
source /opt/fable_lane/p9_b4.env; K=$1; G=$S/p9_b4/gate; mkdir -p $G; cd $W
git update-index --no-assume-unchanged rebuild/build_candidates.ps1; git reset -q --hard; git clean -fdq -- rebuild ghidra_out docs tools naming; git fetch -q origin FullDecomp && git checkout -q --detach FETCH_HEAD || exit 3
P=$W/rebuild/candidates/manual/pending/2026-12-22_b4; mkdir -p $P; rm -rf $P/$K; cp -r $FABLE_KITS_OUT/$K $P/$K
LAND_PRE=1 nice -n 10 bash $LT/coordinator/kit/land_check.sh $P/$K $G/$K.pre > $G/$K.pre.log 2>&1; echo "rc=$? at $(git rev-parse --short=10 HEAD)"; tail -${2:-6} $G/$K.pre.log
sed -e "s#$W#\$W#g" -e "s#$S/#\$S/#g" $G/$K.pre.log > $FABLE_KITS_OUT/$K/logs/precheck.log
git reset -q --hard; git clean -fdq -- rebuild ghidra_out docs tools naming; echo PRE_DONE
