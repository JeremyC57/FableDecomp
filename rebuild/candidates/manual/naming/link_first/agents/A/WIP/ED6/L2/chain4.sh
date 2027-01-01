S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; K=$S/keep/ED6; L=$S/lanes/ED2; export W=$S/wt_ed2
bash $S/keep/ED2/restore.sh; git -C $W status --porcelain | head -3; nice -n 10 bash $K/census3.sh $L/n1/w/LEFT2/rows | tail -2
nice -n 10 bash $K/L2/tree6b.sh > $K/L2/tree6b.out 2>&1; grep "clashes\|selection-change\|new-self check" $K/L2/6b.log | cut -c1-330; grep -q ", 0 clashes" $K/L2/6b.log || { echo "6B NOT CLEAN"; exit 1; }
bash $S/keep/ED2/restore.sh; nice -n 10 bash $K/L2/buildonly.sh > $L/build_C_ONE_LEFT2.log 2>&1; cut -c1-420 $L/build_C_ONE_LEFT2.log | tail -18; echo CHAIN4 END
