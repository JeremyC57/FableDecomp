#!/bin/bash
# throw.sh [KIT...]: wt2 (own clone, push address no_push) = latest FullDecomp, plus the named queued kits as one throwaway commit. Never pushed, never merged.
source /opt/fable_lane/p9_b6/env2; cd $W || exit 1
[ "$(git remote get-url --push origin)" = no_push ] || { echo "STOP push address"; exit 1; }
git -C /opt/fable_lane/wt_b6 fetch -q origin FullDecomp; git fetch -q /opt/fable_lane/wt_b6 refs/remotes/origin/FullDecomp || { echo STOP fetch; exit 1; }
git update-index --no-assume-unchanged rebuild/build_candidates.ps1; git reset -q --hard; git clean -fdq -- rebuild ghidra_out docs; git checkout -q --detach FETCH_HEAD || { echo STOP checkout; exit 1; }
if ! cmp -s $S/p9_b6/tools/wt2_sparse.txt .git/info/sparse-checkout; then   # as B7's wt2: without the kit batches and pending folders the builder does not read (2.5 GB)
  mkdir -p .git/info; cp $S/p9_b6/tools/wt2_sparse.txt .git/info/sparse-checkout; git config core.sparseCheckout true; git read-tree -mu HEAD || { echo STOP sparse; exit 1; }; fi
git update-ref refs/remotes/origin/FullDecomp HEAD   # local_models.py compares with this ref
B=$(git log -1 --format=%h)
for k in "$@"; do P=$W/rebuild/candidates/manual/pending/zz_throw; mkdir -p $P; cp -r $S/codex_review/kits/$k $P/$k
 LAND_PRE=1 nice -n 10 bash $LT/coordinator/kit/land_check.sh $P/$k $S/p9_b6/try/throw_$k > $S/p9_b6/try/throw_$k.log 2>&1; tail -1 $S/p9_b6/try/throw_$k.log | grep -q "KIT_${k}_PRECHECK_PASS" || { echo "STOP $k"; tail -4 $S/p9_b6/try/throw_$k.log; exit 1; }
done
rm -rf $W/rebuild/candidates/manual/pending/zz_throw; [ -n "$*" ] || { echo "base $B, no throwaway"; exit 0; }
git add -A rebuild ghidra_out docs; git -c user.name=b6 -c user.email=b6@localhost commit -q -m "THROWAWAY (never pushed): $B + $*"; echo "base $B throwaway $(git log -1 --format=%h)"
