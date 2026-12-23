# rebase.sh KDIR KIT : w2 (holding the kit's sources) moves to the newest FullDecomp; base.json and MOVES.tsv are made again
source /opt/fable_lane/p9_b4.env; export FABLE_ROOT=$S/p9_b4/w2; cd $FABLE_ROOT || exit 1; git diff > $1/tree.patch; git -C $W fetch -q origin FullDecomp; git fetch -q $W refs/remotes/origin/FullDecomp
git reset -q --hard; git checkout -q --detach FETCH_HEAD; git log -1 --format=%h; python3 tools/decomp_pipeline/naming_status.py --out $1/out/_work/trkb --dump-rec $1/out/_work/base.json > /dev/null; git apply $1/tree.patch || exit 1
W=$FABLE_ROOT python3 $S/p9_b4/tools/fresh.py $S/codex_review/kits/$2 | tail -1; python3 $S/p9_b4/tools/moves.py $1 $2
