#!/bin/bash
# build_check.sh KIT [build options]: in W: clean, mk2w, finish, README, sha, allchecks; stops when the build did not end well
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=${1:?}; shift; cd $W || exit 1; export GIT_OPTIONAL_LOCKS=0
c() { git reset -q; git checkout -q -- .; git clean -fdq rebuild ghidra_out; }
if [ -s $L/k/$N/newhdr.txt ]; then for h in $(cut -d' ' -f2- $L/k/$N/newhdr.txt); do git cat-file -e "${BASE:-HEAD}:rebuild/include/$h" 2>/dev/null || { echo "new header $h is not in the base commit: run hdrcommit.sh first"; echo BUILD_FAILED; exit 1; }; done; fi
for x in HOME_CHANGE LEAFEQ_SITE; do rm -f $L/k/$N/$x.tsv; [ -f $L/k/$N/kitfiles/$x.tsv ] && cp $L/k/$N/kitfiles/$x.tsv $L/k/$N/; done   # the builder reads it beside KIT.tsv
c; bash $L/v12/one03/t/testsfirst.sh $N || { echo BUILD_FAILED; exit 1; }; python3 $L/v12/one03/t/censuspre.py $N || { echo BUILD_FAILED; exit 1; }; python3 $L/v12/one03/t/taken.py $N || { echo BUILD_FAILED; exit 1; }; [ -n "$BASE" ] && git checkout -q --detach $BASE; git log --oneline -1; python3 $L/v12/one03/t/censusfull.py $L/pm/census_missing.txt || { echo "the census cache is not complete for this commit (list: pm/census_missing.txt)"; echo BUILD_FAILED; exit 1; }; bash $L/v12/one03/t/mk2w.sh $N "$@" > $L/mk_$N.log 2>&1; tail -4 $L/mk_$N.log | cut -c1-300; grep -q "^build exit 0" $L/mk_$N.log || { echo BUILD_FAILED; exit 1; }
c; [ -n "$BASE" ] && [ -n "$DROP" ] && git checkout -q --detach $DROP; export PYTHONPATH=$L/v12/one03/t FABLE_ROOT=$W FABLE_REPO=$W; [ -f $L/k/$N/post_build.sh ] && . $L/k/$N/post_build.sh; python3 $L/v12/one03/t/finish.py $N 2>&1 | tail -2 | cut -c1-200; [ -f $L/k/$N/after_finish.sh ] && . $L/k/$N/after_finish.sh
[ -s $L/k/$N/newhdr.txt ] && python3 $L/v12/one03/t/addhdr.py $N $(cat $L/k/$N/newhdr.txt)
[ -d $L/k/$N/kitfiles ] && cp $L/k/$N/kitfiles/* $KITS/$N/
[ -s $KITS/$N/LEFT.tsv ] && { bash $L/v12/one03/t/leftck.sh $N || { echo "the packer left rows or lines out (LEFT.tsv)"; echo BUILD_FAILED; exit 1; }; }
python3 $L/v12/one03/t/selfmulti.py $N
cp $L/k/$N.README.md $KITS/$N/README.md; bash $L/v12/one03/t/stagesha.sh $N; CHKTREE=$W nice bash $L/v12/one03/t/allchecks.sh $N > $L/ac_$N.log 2>&1; tail -5 $L/ac_$N.log | cut -c1-200; echo CHECKED
