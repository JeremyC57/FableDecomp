S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; K=$S/keep/ED6; W=$S/wt_ed2
bash $K/L1/redoL1.sh LEFT1 > $K/L1/redo.log 2>&1; grep -q "REDO END" $K/L1/redo.log && grep -q "patch applies" $K/L1/redo.log || { echo "REDO NOT CLEAN"; exit 1; }
[ -z "$(git -C $W status --porcelain)" ] || { echo "TREE NOT CLEAN"; exit 1; }
git -C $W checkout -q --detach $(sed 's/BASE=\([0-9a-f]*\).*/\1/' $K/L1/base.txt); bash $K/L1/b4.sh
