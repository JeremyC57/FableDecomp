# chain1.sh : redo, trial 6b, header proof, build of C_ONE_LEFT2; each step only when the one before is clean
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; K=$S/keep/ED6; L=$S/lanes/ED2; export W=$S/wt_ed2
nice -n 10 bash $K/L2/redoL2.sh LEFT2 > $K/L2/redo.log 2>&1; grep -q "patch applies" $K/L2/redo.log && grep -q "REDO END" $K/L2/redo.log || { echo "REDO NOT CLEAN"; exit 1; }
grep "BAD\|FAIL\|PASS\|CHK" $K/L2/redo.log | cut -c1-160
git -C $W status --porcelain > /dev/null; nice -n 10 bash $K/L2/tree6b.sh > $K/L2/tree6b.out 2>&1; grep -q ", 0 clashes" $K/L2/6b.log || { echo "6B NOT CLEAN"; exit 1; }; grep "selection-change\|new-self check" $K/L2/6b.log | cut -c1-330
bash $K/hdproof.sh LEFT2 engine/CIDrawEnvironment.h engine/CPlayerManager.h engine/CPlayer.h 2>&1 | tail -9 | cut -c1-300
git -C $W status --porcelain > /dev/null; W=$S/wt_ed2 bash $S/keep/ED2/restore.sh; [ -z "$(git -C $S/wt_ed2 status --porcelain)" ] || { echo "TREE NOT CLEAN"; exit 1; }
git -C $S/wt_ed2 checkout -q --detach afc0ed113f; bash $K/L2/buildonly.sh > $L/build_C_ONE_LEFT2.log 2>&1; grep "^build:\|STOP" $L/build_C_ONE_LEFT2.log | cut -c1-300; echo "CHAIN1 END"
