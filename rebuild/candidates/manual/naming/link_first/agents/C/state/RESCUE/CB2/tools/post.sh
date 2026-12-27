# post.sh KIT : the checks after fin.sh and before the sha, one after the other -> r/KIT/post.out, ends POST_DONE
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=$1; R=$L/r/$K; export S L FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe"
cd $S/wt_cb2_g; {
echo "head $(git log -1 --format=%h) $(date +%T)"
echo "== hdreq"; nice -n 8 python3 $S/research/hdreq.py $K > $R/hdreq.out 2>&1; head -1 $R/hdreq.out | cut -c1-300
echo "== lencheck"; nice -n 8 python3 $S/research/lencheck.py $K 2>&1 | tail -3 | cut -c1-300
echo "== memcheck"; nice -n 8 python3 $L/tools/memcheck.py $K 2>&1 | tail -4 | cut -c1-300
echo "== clone_size"; [ -d $S/codex_review/kits/$K/stage/rebuild/include ] && nice -n 8 python3 $L/tmp/cs/clone_size.py $S/codex_review/kits/$K/stage/rebuild/include 2>&1 | tail -3 | cut -c1-300
echo "== thinflags"; nice -n 8 python3 $L/tools/thinflags.py $K 2>&1 | tail -3 | cut -c1-300
echo "== viewcheck"; nice -n 8 python3 $S/research/viewcheck.py $S/codex_review/kits/$K 2>&1 | tail -3 | cut -c1-300
echo "== listrows"; python3 $L/tools/listrows.py $K
echo "== headcmp"; bash $L/tools/headcmp.sh $K 2>&1 | tail -4 | cut -c1-300
echo "== stagecheck"; grep -v '^#' $S/codex_review/kits/$K/rows.txt 2>/dev/null | wc -l
echo POST_DONE; } > $R/post.out 2>&1
