# dccheck.sh : harmless_copy.py check() for the 17 lines with the kit's texts in wt_ed2 and the pair 0051c110:00507070 in the link order; the tree goes back to HEAD afterwards
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; K=$S/keep/ED6; unset ED6W; export W=$S/wt_ed2; source $S/wine/env.sh; export FABLE_EXE
[ -z "$(git -C $W status --porcelain -- rebuild tools ghidra_out docs)" ] || { echo "tree not clean"; exit 1; }
cp -r $N/w/LEFT3/rebuild/. $W/rebuild/; cd $W; OL=tools/decomp_pipeline/linux_lane/lane_tools/coordinator/order_link.py
echo "thin with the kit's texts:"; python3 $OL --thin 2>&1 | tail -3 | cut -c1-300
python3 $OL --write 0051c110:00507070 2>&1 | tail -2 | cut -c1-300; git diff --stat -- rebuild/oracles | tail -3
python3 $K/L3/selfapply.py; cd $N; python3 $K/L3/mkdc.py check
bash $S/keep/ED2/restore.sh > /dev/null 2>&1; git -C $W status --porcelain | head -3; echo DCCHECK END
