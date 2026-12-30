# run.sh: C_NSOUND_2 (ticket of lane 4 first; C_NSOUND_1 has to stand in the base): lists, 6b, class tables, then build line and pre-check
S=SCRATCH; L=$S/lanes/CD2; source $L/ht.sh>/dev/null; S=SCRATCH; L=$S/lanes/CD2; export S L FABLE_EXE; cd $L/n2; K=C_NSOUND_2
grep -q g_pfnAssertHook $L/tree/rebuild/src/compiled/00/c4/unattributed_CMailboxTake00c48860_00c48860.cpp && [ -f $L/tree/rebuild/include/libpk/CASyncDecoder.h ] || { echo "STOP C_NSOUND_1 or C_WHDR_ENG is not in the base"; exit 1; }
cp $S/lanes/HEAD4 commit.txt; bash fill.sh | grep "^[0-9]* rows\|NO LINE"; bash $L/tools/unwpar.sh $K; bash $L/tools/kitchk.sh $K n2 > kitchk.log 2>&1; tail -9 kitchk.log | cut -c1-250; bash vt6b.sh | tee vt6.log
grep -q "6B VERDICT $K PASS rc 0, 0 clashes" kitchk.log && grep -q "^VT6 $K PASS" vt6.log || { echo "NOT CLEAN, no build"; exit 1; }
[ "$1" = trial ] && { echo TRIALDONE; exit 0; }
nice -n 10 bash build1.sh > build1.log 2>&1; tail -12 build1.log | cut -c1-250; echo RUNDONE
