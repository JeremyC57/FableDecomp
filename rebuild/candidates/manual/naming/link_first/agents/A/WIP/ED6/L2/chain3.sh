S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; K=$S/keep/ED6; L=$S/lanes/ED2
W=$S/wt_ed2 bash $S/keep/ED2/restore.sh; nice -n 10 bash $K/L2/redoL2.sh LEFT2 > $K/L2/redo.log 2>&1; grep -q "REDO END" $K/L2/redo.log && grep -q "patch applies" $K/L2/redo.log && ! grep -q FAIL $K/L2/redo.log || { echo "REDO NOT CLEAN"; exit 1; }
nice -n 10 bash $K/L2/buildonly.sh > $L/build_C_ONE_LEFT2.log 2>&1; cut -c1-420 $L/build_C_ONE_LEFT2.log | tail -18; echo CHAIN3 END
