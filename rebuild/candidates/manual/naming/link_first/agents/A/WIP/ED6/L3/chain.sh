# chain.sh [build] : census, trial 6b with the kit's texts; with 'build' also the flag commit and the builder
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; K=$S/keep/ED6; L=$S/lanes/ED2; export W=$S/wt_ed2 GATE_JOBS=2
bash $S/keep/ED2/restore.sh; [ -z "$(git -C $W status --porcelain)" ] || { echo "TREE NOT CLEAN"; exit 1; }
if [ "$1" != build ]; then
nice -n 10 bash $K/census3.sh $L/n1/w/LEFT3/rows | tail -2
nice -n 10 bash $K/L3/tree6b.sh > $K/L3/tree6b.out 2>&1; grep "clashes\|selection-change\|new-self check" $K/L3/6b.log | cut -c1-330; grep -q ", 0 clashes" $K/L3/6b.log || { echo "6B NOT CLEAN"; grep CLASH $K/L3/6b.log | cut -c1-250; exit 1; }
else
bash $K/L3/flagcommit.sh $(sed 's/.*DROP=//' $K/L3/base.txt) > $K/L3/base.new 2> $K/L3/flag.log; grep -q '^BASE=' $K/L3/base.new || { echo "NO FLAG COMMIT"; cat $K/L3/flag.log | tail -5; exit 1; }; cp $K/L3/base.new $K/L3/base.txt; cat $K/L3/base.txt
git -C $W checkout -q --detach $(sed 's/BASE=\([0-9a-f]*\).*/\1/' $K/L3/base.txt); bash $S/keep/ED2/restore.sh
nice -n 10 bash $K/L3/buildonly.sh > $L/build_C_ONE_LEFT3.log 2>&1; cut -c1-420 $L/build_C_ONE_LEFT3.log | tail -22
fi; echo CHAIN END
