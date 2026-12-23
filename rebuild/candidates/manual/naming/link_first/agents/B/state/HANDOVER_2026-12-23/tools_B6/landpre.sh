#!/bin/bash
# landpre.sh KIT [FOLDER] [TREE] : before every gate: land_check's own pre-check (LAND_PRE=1: files, stale stages, policy, tables, residual binders, tracker against
# EXPECTED_MOVES and spellings gained) on the finished kit folder, on FullDecomp as it is now. TREE is a clean tree of mine that no build or gate uses. Ends LANDPRE rc=N.
export GATE_JOBS=2; source LANEROOT/p9_b6.env; K=$1; F=${2:-$FABLE_KITS_OUT/$K}; [ -z "$3" ] || W=$3; G=$S/p9_b6/gate; F=$(realpath $F); cd $W || exit 1
git reset -q --hard; git clean -fdq -- rebuild ghidra_out docs tools naming; git fetch -q origin FullDecomp && git checkout -q --detach FETCH_HEAD || exit 3
P=$W/rebuild/candidates/manual/pending/2026-12-22_b6; mkdir -p $P; rm -rf $P/$K; cp -r $F $P/$K
LAND_PRE=1 nice -n 10 bash $LT/coordinator/kit/land_check.sh $P/$K $G/$K.pre > $G/$K.pre.log 2>&1; rc=$?; echo "base $(git rev-parse --short=10 HEAD)"; tail -4 $G/$K.pre.log | cut -c1-300
git reset -q --hard; git clean -fdq -- rebuild ghidra_out docs tools naming; rm -rf $G/$K.pre; grep -q "PRECHECK_PASS" $G/$K.pre.log && [ $rc = 0 ]; r=$?; echo "LANDPRE rc=$r"; exit $r
