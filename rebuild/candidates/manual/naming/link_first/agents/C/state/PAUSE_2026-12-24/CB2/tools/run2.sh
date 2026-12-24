source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh; cd $W
for n in 1 2; do K=C_COUNTEDPTR_$n; bash $L/tools/mkkit.sh $K $L/b$n $(cat $L/ptr/k$n.txt) > $L/$K.build.log 2>&1; tail -1 $L/$K.build.log
git diff > $L/b$n/edits.patch; mkdir -p $KITS; rm -rf $KITS/$K; mkdir -p $KITS/$K; (cd $L/b$n/$K && tar cf - --exclude=_work .) | tar xf - -C $KITS/$K; mkdir -p $KITS/$K/logs; cp $L/b$n/$K.tsv $L/b$n/HAND.tsv $L/b$n/edits.patch $KITS/$K/logs/
git checkout -q -- rebuild; nice -n 10 python3 $LT/link_first/coordinator/kit_tests.py $K > $KITS/$K/logs/kit_tests.log 2>&1; tail -1 $KITS/$K/logs/kit_tests.log
bash $L/tools/pre.sh $KITS/$K | tail -1; done
echo ALLDONE
