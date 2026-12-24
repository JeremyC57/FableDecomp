# one.sh KIT ROWFILE [apply script]: build, install in $KITS (README kept), kit tests, pre-check
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh; cd $W; K=$1; B=$L/w_$K
[ -n "$3" ] && export APPLY=$3
bash $L/tools/mkkit.sh $K $B $(cat $2) > $L/$K.build.log 2>&1; echo "$K: $(tail -1 $L/$K.build.log)"
git diff > $B/edits.patch; [ -f $KITS/$K/README.md ] && cp $KITS/$K/README.md $B/README.keep; rm -rf $KITS/$K; mkdir -p $KITS/$K; (cd $B/$K && tar cf - --exclude=_work .) | tar xf - -C $KITS/$K; mkdir -p $KITS/$K/logs; cp $B/$K.tsv $B/HAND.tsv $B/edits.patch $KITS/$K/logs/
[ -f $B/README.keep ] && cp $B/README.keep $KITS/$K/README.md
git checkout -q -- rebuild; nice -n 10 python3 $LT/link_first/coordinator/kit_tests.py $K > $KITS/$K/logs/kit_tests.log 2>&1; tail -1 $KITS/$K/logs/kit_tests.log
bash $L/tools/pre.sh $KITS/$K | tail -1
