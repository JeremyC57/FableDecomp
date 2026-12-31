# step3d.sh KIT [ct] : gate step 3d (orphaned spellings) on the packed kit ahead of the build, in the lane's own tree wt_cb2 (real files: the gate's grep -r does not follow links, a tree of links found "0 candidates"),
# reset before and after as pre.sh does. Stage over HEAD, tables of gate6.sh (run it first), then the line of land_check.sh itself. 'ct' = counter-test: the stage without 00c10ba0-like rows: argument 2 is the path of one
# stage file that is NOT laid; its old names must then be found. Ends "STEP3D KIT rc n candidates n uncleared n"
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh; L0=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2; K=$1; SKIP=$2; NR=$S/codex_review/kits/$K; O=$L0/tmp/s3d/$K; renice -n 19 $$ >/dev/null
exec 9> $L0/W.lock; flock 9; cd $W || exit 1; [ "$PWD" = $S/wt_cb2 ] || { echo "STEP3D STOP wrong tree $PWD"; exit 1; }
git checkout -q -- . ; git clean -fdq rebuild tools ghidra_out; rm -rf "${L0:?}/tmp/s3d/${K:?}"; mkdir -p $O
cp -r $NR/stage/rebuild/. rebuild/; [ -z "$SKIP" ] || git checkout -q -- $SKIP; for f in reloc_bindings self_symbols; do cp $L0/tmp/g6/$K/tree/rebuild/oracles/$f.tsv rebuild/oracles/; done
git show HEAD:rebuild/oracles/self_symbols.tsv > $O/self_symbols_head.tsv; git show HEAD:rebuild/oracles/reloc_bindings.tsv > $O/reloc_bindings_head.tsv
source $S/wine/env.sh >/dev/null 2>&1; S=/tmp/claude-0/s/912842151751/scratchpad; export S W=$PWD FABLE_ROOT=$PWD FABLE_REPO=$PWD PP_CACHE=$S/pp_cache_links_n1 ORPHAN_CACHE=$S/swarm/names1/orph/cache ORPHAN_JOBS=2 PYTHONDONTWRITEBYTECODE=1 FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe"
owners=$(awk -F'\t' 'NR>1 && $1!=""{print $1}' $NR/OWNERS.tsv | tr '\n' ' ')
python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/orphan_check.py $NR $O $O/self_symbols_head.tsv $O/reloc_bindings_head.tsv $owners > $O/ORPHAN.txt 2>&1; rc=$?
git checkout -q -- . ; git clean -fdq rebuild tools ghidra_out
echo "STEP3D $K at $(git log -1 --format=%h) rc $rc candidates $(grep -oP '\d+(?= landed candidate)' $O/ORPHAN.txt) uncleared $(grep -cP '\t(ORPHAN|COMPILE_FAIL|booked, shape DIFFERENT)$' $O/ORPHANS.tsv)"; tail -n +2 $O/ORPHANS.tsv | cut -c1-200 | head -20
