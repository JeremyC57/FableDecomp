# tree6b.sh : kit text of LEFT1 into the tree, trial 6b (the whole list in L1/6b.log), then the tree back to HEAD
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; K=$S/keep/ED6; unset ED6W; export W=$S/wt_ed2
[ -z "$(git -C $W status --porcelain -- rebuild tools ghidra_out docs)" ] || { echo "tree not clean"; exit 1; }
cp -r $N/w/LEFT1/rebuild/. $W/rebuild/
bash $K/trial6b.sh LEFT1 > $K/L1/6b.log 2>&1
bash $S/keep/ED2/restore.sh > /dev/null 2>&1; git -C $W status --porcelain | head -3; cut -c1-330 $K/L1/6b.log
