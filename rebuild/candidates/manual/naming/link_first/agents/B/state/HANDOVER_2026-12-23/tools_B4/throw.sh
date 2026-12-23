#!/bin/bash
# throw.sh [KIT...]: w2 (own clone, push address no_push) = latest FullDecomp, plus the named kits as one throwaway commit. Never pushed, never merged. After p9_b6's tool.
source LANEROOT/p9_b4.env; B4=$S/wt_b4; W=$S/p9_b4/w2; export W FABLE_ROOT=$W; cd $W || exit 1
[ "$(git remote get-url --push origin)" = no_push ] || { echo "STOP push address"; exit 1; }
[ $(ls .git/objects/pack/*.pack | wc -l) -gt 10 ] && nice -n 19 git repack -adq --window=10   # each fetch leaves a pack of 58 MB
git -C $B4 fetch -q origin FullDecomp; git fetch -q $B4 refs/remotes/origin/FullDecomp || { echo STOP fetch; exit 1; }
git update-ref refs/remotes/origin/FullDecomp FETCH_HEAD; git reset -q --hard; git clean -fdq -- rebuild ghidra_out docs tools naming; git checkout -q --detach FETCH_HEAD || { echo STOP checkout; exit 1; }
B=$(git log -1 --format=%h); P=$W/rebuild/candidates/manual/pending/zz_throw
for k in "$@"; do mkdir -p $P; cp -r $S/codex_review/kits/$k $P/$k
 LAND_PRE=1 nice -n 10 bash $LT/coordinator/kit/land_check.sh $P/$k $S/p9_b4/try/throw_$k > $S/p9_b4/try/throw_$k.log 2>&1; tail -1 $S/p9_b4/try/throw_$k.log | grep -q "KIT_${k}_PRECHECK_PASS" || { echo "STOP $k"; tail -4 $S/p9_b4/try/throw_$k.log; exit 1; }
done
rm -rf $P; [ -n "$*" ] || { echo "base $B, no throwaway"; exit 0; }
git add -A rebuild ghidra_out docs; git -c user.name=b4 -c user.email=b4@localhost commit -q -m "THROWAWAY (never pushed): $B + $*"; echo "base $B throwaway $(git log -1 --format=%h)"
