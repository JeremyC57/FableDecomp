# addtests.sh KIT ROW.. : the kit is built and only behaviour tests are missing: patches/ROW.test.patch into KITS/KIT (stage, FILES.tsv, logs/edits.patch), all kit tests again, then all of pre6 on that kit
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh; K=$1; shift; X=$KITS/$K; D=$L/w_$K
exec 9> $L/W.lock; flock 9; exec 8> $L/heavy.lock; flock 8
cd $W; git checkout -q -- . ; git clean -fdq rebuild tools ghidra_out; b=$(sed -n "s/^== $K at \([0-9a-f]*\) .*/\1/p" $L/bk_$K.out | tail -1); git checkout -q --detach $b; echo "== addtests $K at $(git log -1 --format=%h) $(date +%T)"
for a in "$@"; do p=$L/r/$K/patches/$a.test.patch; f=$(sed -n 's#^--- a/##p' $p); [ -e $X/stage/$f ] && { echo "exists $f"; exit 1; }
  mkdir -p $X/stage/$(dirname $f); git show HEAD:$f > $X/stage/$f; h=$(sha1sum < $X/stage/$f | cut -c1-40); (cd $X/stage; GIT_CEILING_DIRECTORIES=$X git apply $p) || exit 1; cmp $X/stage/$f $L/r/$K/et/$a.cpp || exit 1
  printf '%s\t%s\t%s\t%s\treplace\t%s\n' $f $(sha1sum < $X/stage/$f | cut -c1-40) $(wc -l < $X/stage/$f) stage/$f $h >> $X/FILES.tsv; cat $p >> $X/logs/edits.patch; done
python3 $LT/link_first/coordinator/kit_tests.py $K > $X/logs/kit_tests.log 2>&1; tail -1 $X/logs/kit_tests.log
grep -q ", 0 not PASS" $X/logs/kit_tests.log || { echo "BK STOP $K (behaviour tests)"; exit 1; }
CB2_ENV=$CB2_ENV bash $L/tools/pre6.sh $K $D
