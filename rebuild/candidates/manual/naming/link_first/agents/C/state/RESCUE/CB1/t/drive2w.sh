# drive.sh NAME [build options]: save W's edits as a patch, prep on the clean tree, put the edits back, build into $L/out/NAME
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; set -u
export W=$S/wt_cb1 FABLE_ROOT=$S/wt_cb1 FABLE_REPO=$S/wt_cb1 GEN4_WT=$S/wt_cb1 LANDVERIFY_WORK=$L/lv_w; mkdir -p $LANDVERIFY_WORK; cd $W
N=$1; shift; K=$L/k/$N; O=$L/out/$N; RB=$W/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py; mkdir -p $O $KEEP
git -C $W add -N rebuild; git -C $W diff --binary > $K.patch.new; git -C $W reset -q; test -s $K.patch.new || { echo "no edits"; exit 1; }; mv $K.patch.new $K.patch   # a stopped build leaves the old patch whole
cp $K.patch $KEEP/$N.patch; mkdir -p $KEEP/$N.in; cp $K/*.tsv $KEEP/$N.in/; cp $O/CATALOG_EDITS.tsv $K/
git -C $W checkout -q -- rebuild && git -C $W clean -fdq rebuild/src rebuild/tests rebuild/include && git -C $W status --porcelain | grep -v '^??' && exit 1
nice -n 10 python3 $RB prep $K/KIT.tsv $O; r=$?; git -C $W apply $K.patch || { echo "patch does not apply"; exit 1; }; [ $r = 0 ] || exit $r
nice -n 10 python3 $RB build $K/KIT.tsv $O --hand $K/HAND.tsv --kit-id $N "$@"; echo "build exit $?"
