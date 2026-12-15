#!/bin/bash
# regen.sh [WORKTREE] : rebuild this kit's tables and expected files at the current origin/FullDecomp, when land_check.sh stopped with
# "regenerate" (the tree moved since BASE). Runs in a scratch worktree (default $S/wt_regen_<kit>), never in the shared checkout:
#   1. census cache delta: stale rows dropped (census tools/inv.py, BASE -> HEAD) and recompiled (census tools/drv.py, cache misses only)
#   2. never-recorded list (census tools/agg.py) and this kit's lines (tools/mk_batch.py <batch>)
#   3. BASE, TABLE_SHA1_BEFORE, then land_check.sh with MEASURE=1 writes EXPECTED_MOVES / SPELLING_MOVES / PK / VT / DESCRIPTIVE deltas
# The regenerated kit folder is left in the worktree; read its land_check log and copy the folder over the committed one.
# Env: S. The census cache ($S/census/cache) and the census removal history ($S/census/hist_removed.tsv) are lane scratch.
set -u -o pipefail
: "${S:?set S}"; N=$(cd "$(dirname "$0")/.." && pwd); KIT=$(basename $N); R=$(git -C "$N" rev-parse --show-toplevel 2>/dev/null || echo /home/user/FableDecomp)
NR=rebuild/candidates/manual/pending/2026-12-15_advisor_work/$KIT   # the kit may run from a scratch copy
W=${1:-$S/wt_regen_$KIT}; CT=$R/rebuild/candidates/manual/pending/2026-12-14_full_census/tools; BATCH=$(cat $N/BATCH)
stop() { echo "REGEN_STOP $*"; exit 1; }
[ "$W" = /home/user/FableDecomp ] && stop "never in the shared checkout"
git -C $R fetch -q origin FullDecomp || stop fetch
if [ -d $W ]; then git -C $W checkout -q --detach origin/FullDecomp || stop checkout; else git -C $R worktree add -q --detach $W origin/FullDecomp || stop worktree; fi
OLD=$(cat $N/BASE); NEW=$(git -C $W rev-parse HEAD); echo "regen $KIT: $OLD -> $NEW"
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$W S
mkdir -p $S/census/logs $S/census/work
python3 $CT/inv.py $W $OLD $NEW $S/census/cache --apply || stop inv
# drv.py writes into $S/census (cache / work / logs) and compiles only the rows whose cache file is missing
(cd $W && CENSUS_TAG=regen- CENSUS_OVERRIDE=$CT/ovr.json python3 $CT/drv.py 0 1) || stop drv
rm -rf $S/census/work/wregen-*
mkdir -p $S/regen_$KIT && (cd $W && python3 $CT/agg.py $W $S/census/cache $S/regen_$KIT/agg) > $S/regen_$KIT/agg.log 2>&1 || stop agg
K=$W/$NR; rm -rf $K; mkdir -p $(dirname $K); cp -r $N $K
(cd $W && python3 $K/tools/mk_batch.py $W $S/census/cache $S/regen_$KIT/agg/NEVER_RECORDED.tsv rebuild/oracles/reloc_bindings.tsv $K $BATCH) || stop mk_batch
echo $NEW > $K/BASE; sha1sum $W/rebuild/oracles/reloc_bindings.tsv | cut -c1-40 > $K/TABLE_SHA1_BEFORE
(cd $W && MEASURE=1 bash $K/land_check.sh $S/regen_$KIT/lc) > $S/regen_$KIT/land_check.log 2>&1 || { tail -5 $S/regen_$KIT/land_check.log; stop land_check; }
git -C $W checkout -q -- rebuild/oracles/reloc_bindings.tsv
tail -3 $S/regen_$KIT/land_check.log; echo "REGEN_OK $KIT at $NEW: $K"
