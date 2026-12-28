# chain.sh KIT : every check of a kit before its build, once: patches, trial of all rows, tests, copies, header readers, access, sd7, pkdok. Ends CHAIN_DONE in r/KIT/chain.out. One run per kit (lock).
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=$1; R=$L/r/$K; exec 7> $R/chain.lock; flock -n 7 || { echo "CHAIN $K runs already"; exit 1; }
rm -f $R/hdreqd.txt $R/copychk.txt $R/ktest.out $R/tfin; exec > $R/chain.out 2>&1
bash $L/tools/rehd.sh $K | grep -vE "takes away" | cut -c1-200; bash $L/r/trn.sh $K tfin $(cat $R/in.txt) > /dev/null 2>&1; echo "TRIAL equal $(grep -c ' EQUAL ' $R/tfin) other $(grep -c ' DIFF \| COMPILE ' $R/tfin)"
(. $L/e.sh; export FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe"; KT_RAW=1 TT=wt_cb2_h bash $L/tools/ktest.sh $K); grep KIT_TESTS $R/ktest.out
bash $L/r/copychk.sh $K > $R/copychk.txt 2>&1; tail -1 $R/copychk.txt; (. $L/e.sh; python3 $L/tools/thincheck.py $K) > $R/thincheck.txt 2>&1; grep "^BAD\|^THINCHECK\|Error" $R/thincheck.txt | cut -c1-250; python3 $L/tools/pkdok.py $K; bash $L/tools/kithomes.sh $K
bash $L/tools/hdreqd.sh $K > $R/hdreqd.txt 2>&1; tail -3 $R/hdreqd.txt
bash $L/r/acc.sh $K > $R/acc.txt 2>&1; tail -1 $R/acc.txt; (export S; cd $S/wt_cb2_g; python3 $S/research/access_def.py $R/in.txt $R/cc/new > $R/accdef.txt 2>&1; echo "ACCDEF rc $? $(head -5 $R/accdef.txt | cut -c1-250)"); bash $L/r/sd7.sh $K > $R/sd7.txt 2>&1; tail -1 $R/sd7.txt; (cd $S/wt_cb2_h; python3 $L/tools/selfmulti.py $K) 2>&1 | tail -4; python3 $L/tools/chainend.py $K $R/chain.out; exit $?
