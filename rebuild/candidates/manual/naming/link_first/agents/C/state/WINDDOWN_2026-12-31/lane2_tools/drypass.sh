# drypass.sh KIT : every list check of a lane 2 kit before its GO, in one run that never stops at a finding (main, 2026-12-30). No build. Result dry/KIT.txt; its end lists all questions and faults together (dryq.py).
# Runs ahead.sh + ahead2.sh (go.sh's list checks), swarm/names1/dry.sh (base, access, tables, words, claims, wrongclass, pre-check with two.sh) and three points of the builder. Again after each landing and each changed list.
# go.sh, pre6 and the gate are unchanged. DRY_TREE=no : the ahead tree stays at its head (tests only)
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; T=$L/tools; K=$1; R=$L/r/$K; D=$L/dry; O=$D/$K.txt; AW=$S/swarm/kitwork/ahead; A=$S/lanes/ahead; mkdir -p $D; renice -n 19 $$ > /dev/null
exec 7> $D/$K.lock; flock -n 7 || { echo "DRYPASS $K runs already"; exit 1; }; [ -s $R/in.txt ] || { echo "no r/$K"; exit 1; }
{ echo "DRYPASS $K $(date '+%d %b %T')"
echo "== builder"; bash $T/rehd.sh $K 2>&1 | cut -c1-250
sed -n 's/.*for f in \$NEWF; do case \$f in \(.*\)) ;; \*).*/\1/p' $T/mktab.sh > $D/$K.pat; [ -s $D/$K.pat ] || echo "FAULT the header list of mktab.sh was not found"
for f in $(git apply --summary $R/more.patch 2>/dev/null | sed -n 's/^ create mode [0-9]* //p'); do eval "case $f in $(cat $D/$K.pat)) ;; *) echo 'FAULT mktab.sh refuses the new header path $f';; esac"; [ -e $S/wt_cb2_h/$f ] && echo "FAULT the new header stands at HEAD: $f"; done
for f in EXPECTED_ADD; do x=$L/extra/$K/$f.tsv; [ -f $x ] && grep -vnP '^[0-9a-f]{8}\t\S+\t\S+$' $x | sed "s/^/FAULT $f.tsv is appended to EXPECTED_MOVES.tsv, no address in line /"; done
python3 $T/linepin.py $K
# the preprocessed text of every reader of a changed header, as gate step 4b compares it (equiv_check.py by hdreqd.sh); again when a header, in.txt or the head has changed since (main, 2026-12-30)
h=$(git -C $S/wt_coord rev-parse origin/FullDecomp-C); if [ -n "$(find $R/inc -name '*.h' 2>/dev/null | head -1)" ]; then if [ "$(cat $R/hdreqd.head 2>/dev/null)" = "$h" ] && [ -z "$(find $R/inc $R/in.txt -type f -newer $R/hdreqd.txt)" ]; then echo "HDREQ as measured at this head"; else rm -f $R/hdreqd.head; bash $T/lowload.sh; bash $T/hdreqd.sh $K; echo $h > $R/hdreqd.head; fi; sed 's/^/HDREQ /' $R/hdreqd.txt | cut -c1-250; else echo "HDREQ no header"; fi
bash $T/lowload.sh; echo "== ahead"; bash $AW/ahead.sh $K > $AW/$K.out 2>&1; cat $AW/$K.out | cut -c1-400; cat $AW/$K.2.out | cut -c1-300
echo "== outclash"; q=$L/r/AH_$K/a2_outclash.txt; grep -q "^OUTCLASH.* clashes 0$" $q || echo "FAULT outclash: no clean end line in $q"   # C_NR402_1's GO stopped at go.sh line 42 after its dry pass (2026-12-30)
grep "^unused" $q | while IFS= read -r l; do grep -qxF "$l" $R/unused.ok 2>/dev/null || echo "FAULT unused.ok has no line: $l"; done
echo "== own objects"; bash $L/r/copychk.sh $K > $R/copychk.txt 2>&1; tail -1 $R/copychk.txt; sed -n 's/^\(\S* \(STALE\|NO OBJECT\|READER FAILED\).*\)/FAULT copychk \1/p' $R/copychk.txt | cut -c1-200; grep -q "NEW 0$" $R/copychk.txt || echo "FAULT copychk: new differing copies (r/$K/copychk.txt)"; bash $T/ownread.sh $K; python3 -B $T/strongnew.py $K | sed -E 's/^(STRONGNEW [0-9a-f]{8} |NO OBJECT)/FAULT strongnew \1/' | cut -c1-300   # retail.sh and the used copies on the trial objects, needed by build6.sh (main, 2026-12-30)
echo "== own tests"; python3 $T/testsall.py $K   # main, 2026-12-31 (C_ONE_11, LINK_FAIL): the test of every row, unwind and thin rows too, must have passed on these texts (ktest.sh)
echo "== local models"; bash $T/lmod.sh $K 2>&1 | grep "^STOP\|^REVIEW\|^LOCAL_MODELS\|Error" | sed "s/^\(STOP\|REVIEW\)/FAULT local_models \1/" | cut -c1-300
echo "== dry"; python3 $T/dryin.py $K 2>&1 | tail -5
exec 6> $A/two.lock; flock 6; while ps -eo args | grep -E "(^| )(\S*/)?(two\.sh|sim\.py|pre\.sh|tests\.sh|orph\.py|why\.py|fin\.py) C_" | grep -v grep > /dev/null; do sleep 10; done
if [ "$DRY_TREE" != no ]; then h=$(git -C $S/wt_coord rev-parse origin/FullDecomp-C); [ "$(git -C $A/t rev-parse HEAD)" = "$h" ] || bash $T/aheadto.sh $h; fi; echo "ahead tree $(git -C $A/t log -1 --format=%h)"
grep -q "^$K " $A/kits.txt || echo "$K ahead/one -" >> $A/kits.txt
rm -rf "$A/one/in/${K:?}"; rm -rf "$D/${K:?}/hobj"; mkdir -p $D/$K/hobj; for a in $(cat $R/in.txt); do [ ! -f $R/cmp/$a.head.obj ] || ln -s $R/cmp/$a.head.obj $D/$K/hobj/$a.obj; done; bash $S/swarm/names1/dry.sh $K $D/$K/in $D/$K/obj "" $D/$K/hobj 6>&-; grep -hE "^(LEAF_MISMATCH|HEADER_POLICY|UNEXPECTED|MISSING) |RESIDUAL$" $A/log/$K.pre.txt | sed 's/^/PRELOG /' | cut -c1-400; [ -s $A/log/$K.orph.txt ] && sed -n "s/^   \(.*'U'.*\)/CALLER \1/p" $A/log/$K.orph.txt | cut -c1-500 || echo "PRELOG NOT RUN orph.py"; echo "== orphans (own names that go; the packed kit is measured again)"; nice -n 19 bash $S/swarm/names1/orph.sh $K $D/$K/in 6>&- 2>&1 | grep "OUTSIDE\|^outside\|NOT MEASURED\|Error" | cut -c1-240; echo "== moves"; cat $A/log/$K.fin.txt | cut -c1-300; grep "BUILD STOP\|SECOND TARGET\|HEADER\|REVERT\|FILE OF NO ROW" $A/log/$K.sim.txt | sed 's/^/SIM /' | cut -c1-300; flock -u 6
echo "DRYPASS_END $K $(date +%T)"; } > $O 2>&1 7>&-
python3 $T/dryq.py $K | tee -a $O
