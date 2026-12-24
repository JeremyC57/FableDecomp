# ktest.sh KIT [ROW...] : behaviour tests of a kit before its build: r/KIT/patch.final (or patches of the rows) on the base text -> $L/kt/codex_review/kits/KIT/stage, then the gate's kit_tests.py with W = wt_cb2_g. Output r/KIT/ktest.out, ends KTEST_DONE
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh; K=$1; shift; R=$L/r/$K; D=$L/kt/codex_review/kits/$K; rm -rf "${L:?}/kt/codex_review/kits/${K:?}"; mkdir -p $D/stage
python3 $L/tools/rkpatch.py $R $(cat $R/rdir) > $R/ktest.patch || { echo "KTEST patch bad"; exit 1; }; [ -f $R/more.patch ] && [ ! -f $R/patch.final ] && cat $R/more.patch >> $R/ktest.patch; [ -f $R/patch.final ] && [ -z "$KT_RAW" ] && { cp $R/patch.final $R/ktest.patch; for t in $R/patches/*.test.patch; do [ -f $t ] && ! grep -qF "$(grep -m1 '^+++' $t)" $R/patch.final && cat $t >> $R/ktest.patch; done; }
for f in $(grep "^--- a/" $R/ktest.patch | sed 's/--- a.//'); do mkdir -p $D/stage/$(dirname $f); git -C $S/wt_cb2_g show HEAD:$f > $D/stage/$f; done
(cd $D/stage; GIT_CEILING_DIRECTORIES=$D git apply $R/ktest.patch) || { echo "KTEST apply bad"; exit 1; }
cp $R/all.txt $D/rows.txt; [ -f $L/extra/$K/CATALOG_EDITS.tsv ] && cp $L/extra/$K/CATALOG_EDITS.tsv $D/
cd $S/wt_cb2_g; T=$LT/link_first/coordinator/kit_tests.py; FABLE_ROOT=$S/wt_cb2_g W=$S/wt_cb2_g S=$L/kt nice -n 8 python3 $T $K "$@" > $R/ktest.out 2>&1; echo KTEST_DONE >> $R/ktest.out
