#!/bin/bash
# throw.sh [KIT...]: wt2 (own clone, push address no_push) = latest FullDecomp, plus the named queued kits as one throwaway commit. Never pushed, never merged.
source LANEROOT/p9_b7/env2; cd $W || exit 1
[ "$(git remote get-url --push origin)" = no_push ] || { echo "STOP push address"; exit 1; }
git fetch -q origin FullDecomp || { echo STOP fetch; exit 1; }
git update-index --no-assume-unchanged rebuild/build_candidates.ps1; git reset -q --hard; git clean -fdq -- rebuild ghidra_out docs; git checkout -q --detach FETCH_HEAD || { echo STOP checkout; exit 1; }
B=$(git log -1 --format=%h)
for k in "$@"; do P=$W/rebuild/candidates/manual/pending/zz_throw; mkdir -p $P; cp -r $S/codex_review/kits/$k $P/$k
 LAND_PRE=1 nice -n 10 bash $LT/coordinator/kit/land_check.sh $P/$k $S/p9_b7/try/throw_$k > $S/p9_b7/try/throw_$k.log 2>&1; tail -1 $S/p9_b7/try/throw_$k.log | grep -q "KIT_${k}_PRECHECK_PASS" || { echo "STOP $k"; tail -4 $S/p9_b7/try/throw_$k.log; exit 1; }
done
rm -rf $W/rebuild/candidates/manual/pending/zz_throw; [ -n "$*" ] || { echo "base $B, no throwaway"; exit 0; }
git add -A rebuild ghidra_out docs; git -c user.name=b7 -c user.email=b7@localhost commit -q -m "THROWAWAY (never pushed): $B + $*"; echo "base $B throwaway $(git log -1 --format=%h)"
