# bk.sh KIT ROWS REN PAIRS PATCH [PKDEBT] : whole kit in the tree of CB2_ENV on the newest origin/FullDecomp: mktab build, install in KITS/KIT (extras from $L/extra/KIT: README.md, VT_ACCEPT.tsv,
# NOHOME_BOOK.tsv, logs/..), kit tests, pre6. Last line: PRE6 OK / PRE6 STOP / BK STOP
source ${CB2_ENV:-/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh}; K=$1; D=$L/w_$K
exec 9> $L/$([ "$W" = "$S/wt_research" ] && echo R || echo W).lock; flock 9
bash $L/tools/lowload.sh   # before the lock, so that a waiting build blocks nobody (2026-12-27)
exec 8> $L/heavy.lock; flock 8      # one heavy job of mine at a time
cd $W; git checkout -q -- . ; git clean -fdq rebuild tools ghidra_out; git checkout -q --detach $(cat $L/r/$K/base.sha 2>/dev/null || echo origin/FullDecomp-C); echo "== $K at $(git log -1 --format=%h) $(date +%T)"
M=$L/cens/missk.$$; python3 -c "import sys,os; sys.path.insert(0,os.environ['LT']+'/naming_batch'); import census_pairs as CP; print('\n'.join(CP.pairs('.',os.environ['CENSUS_CACHE'],addrs=set(open(sys.argv[1]).read().split()))[1]))" $2 > $M   # rows of the kit that landed text changed since: into my own census copy
[ -s $M ] && [ -n "$(tr -d '[:space:]' < $M)" ] && { S=$L/cens CENSUS_TAG=cb2k$$_ nice -n 10 python3 $S/census/drv.py 0 1 $M > $L/cens/census/logs/cb2_k.log 2>&1; echo "census: filled $(grep -c . $M)"; }
python3 $L/tools/premiss.py $2 $3 $4 > $M.2; [ -s $M.2 ] && [ -n "$(tr -d '[:space:]' < $M.2)" ] && { S=$L/cens CENSUS_TAG=cb2m$$_ nice -n 10 python3 $S/census/drv.py 0 1 $M.2 > $L/cens/census/logs/cb2_m.log 2>&1; echo "census: filled $(grep -c . $M.2) rows whose text holds an old name"; }; rm -f $M.2
bash $L/tools/mktab.sh $K $D $2 $3 $4 $5 $6 > $L/$K.build.log 2>&1; cd $W; git checkout -q -- rebuild; git clean -fdq rebuild tools ghidra_out
tail -1 $L/$K.build.log; grep -q " 0 lines left" $L/$K.build.log || { echo "BK STOP $K"; exit 1; }
bash $L/tools/hand.sh $K $D || { echo "BK STOP $K (hand rows)"; exit 1; }
X=$KITS/$K; mkdir -p $L/extra/$K; [ -f $L/extra/$K/README.md ] || { [ -f $X/README.md ] && cp $X/README.md $L/extra/$K/; }
rm -rf $X; mkdir -p $X; cp -r $D/$K/. $X/; rm -rf $X/_work; mkdir -p $X/logs; cp $D/$K.tsv $D/HAND.tsv $X/logs/; cp $5 $X/logs/edits.patch; cp -r $L/extra/$K/. $X/; [ ! -f $L/r/$K/anon.txt ] || sed -i -E 's/\?A0x[0-9a-f]{8}@/?A0x@/g' $X/LEAFEQ.tsv; [ ! -f $L/r/$K/anon.txt ] || { grep -q " " $L/r/$K/anon.txt && python3 $L/tools/anonfix.py $L/r/$K/anon.txt $X/OWNERS.tsv || sed -i -E "s/\?A0x[0-9a-f]{8}@/?A0x$(cat $L/r/$K/anon.txt)@/g" $X/OWNERS.tsv; }; [ -f $X/LEFT_ADD.tsv ] && { cat $X/LEFT_ADD.tsv >> $X/LEFT.tsv; rm $X/LEFT_ADD.tsv; }; [ -f $X/RESIDUAL_ADD.tsv ] && { cat $X/RESIDUAL_ADD.tsv >> $X/RESIDUAL_OK.tsv; rm $X/RESIDUAL_ADD.tsv; }; [ -f $X/TABLE_ADD.tsv ] && { cat $X/TABLE_ADD.tsv >> $X/TABLE_CHANGES.tsv; mv $X/TABLE_ADD.tsv $X/logs/; }; [ -f $X/EXPECTED_ADD.tsv ] && { cat $X/EXPECTED_ADD.tsv >> $X/EXPECTED_MOVES.tsv; mv $X/EXPECTED_ADD.tsv $X/logs/; }; [ -f $X/EXPECTED_DROP.tsv ] && { python3 $L/tools/expdrop.py $X || exit 1; }; [ -f $X/DESCRIPTIVE.tsv ] && python3 $L/tools/expdesc.py $X
awk -F'\t' '($1=="delete"||$1=="replace") && !/was:/{print "DESCRIPTIVE.tsv without was: " $2; b=1} END{exit b}' $X/DESCRIPTIVE.tsv 2>/dev/null || { [ -f $X/DESCRIPTIVE.tsv ] && { echo "BK STOP $K (descriptive lines)"; exit 1; }; }
[ ! -f $L/r/$K/newrow.py ] || python3 $L/r/$K/newrow.py $K $D || { echo "BK STOP $K (new row)"; exit 1; }   # 2026-12-27: a kit with a new row (C_PSCTAB_1), pattern C_CAFILE_1
python3 $LT/link_first/coordinator/kit_tests.py $K > $X/logs/kit_tests.log 2>&1; tail -1 $X/logs/kit_tests.log
grep -q ", 0 not PASS" $X/logs/kit_tests.log || { grep -vE " PASS$|^KIT_TESTS" $X/logs/kit_tests.log | head -20; echo "BK STOP $K (behaviour tests)"; exit 1; }
CB2_ENV=$CB2_ENV bash $L/tools/pre6.sh $K $D
