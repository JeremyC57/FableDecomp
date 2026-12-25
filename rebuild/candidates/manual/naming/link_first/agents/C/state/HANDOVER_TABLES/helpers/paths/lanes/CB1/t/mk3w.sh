#!/bin/bash
# mk3w.sh KIT [build options]: like mk2w.sh for a patch that brings NEW shared headers: one local commit with only these headers while the kit is built (main 2026-12-23), dropped at the end;
# their files and `add` lines go into out/KIT. Never pushed. Leaves W clean on its base commit.
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=${1:?}; shift; export W=$S/wt_cb1 FABLE_ROOT=$S/wt_cb1 FABLE_REPO=$S/wt_cb1; cd $W || exit 1
[ -z "$(git status --porcelain | grep -v '^??')" ] || { echo dirty; exit 1; }
BASE=$(git rev-parse HEAD); echo $BASE > $L/k/$N.base; F=$L/k/$N.full.patch; cp $L/k/$N.patch $F; NEW=$(git apply --summary $F | sed -n 's/^ create mode [0-9]* \(rebuild\/include\/.*\.h\)$/\1/p'); [ -n "$NEW" ] || { echo "no new header"; exit 1; }
X=(); I=(); for f in $NEW; do [ -e $f ] && { echo "exists $f"; exit 1; }; X+=(--exclude=$f); I+=(--include=$f); done
git apply "${I[@]}" $F && git add $NEW && git commit -q -m "local build commit, never pushed: new shared header of $N

Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/session_011aNt1Zsou47mBorH99JJjo" || exit 1; git show --stat --format=%s HEAD
mkdir -p $L/out/$N; python3 $L/t/author.py $L/out/$N $L/k/$N.spec.tsv; [ -s $L/k/$N/DESCRIPTIVE.tsv ] && cp $L/k/$N/DESCRIPTIVE.tsv $L/out/$N/
git apply "${X[@]}" $F && bash $L/t/drive2w.sh $N "$@" > $L/mk3_$N.log 2>&1; cat $L/mk3_$N.log
if grep -q "build exit 0" $L/mk3_$N.log; then for f in $NEW; do mkdir -p $L/out/$N/stage/$(dirname $f); git show HEAD:$f > $L/out/$N/stage/$f; printf '%s\t%s\t%s\tstage/%s\tadd\t\n' $f $(git show HEAD:$f | sha1sum | cut -d' ' -f1) $(git show HEAD:$f | wc -l) $f >> $L/out/$N/FILES.tsv; done; fi
mv $F $L/k/$N.patch; git checkout -q -- .; git clean -fdq rebuild/src rebuild/tests rebuild/include; git checkout -q --detach $BASE; echo "W back on $(git log -1 --oneline)"; git status --short | head -3; echo MK3 END
