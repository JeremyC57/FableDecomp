# rk1.sh KIT GOODFILE RDIR : reader kit, step 1: base = origin/FullDecomp-C in wt_cb2 (text with the reader's patches) and wt_cb2_g (HEAD); compiles both sides, writes KIT's rows, names, pairs, patch to $L/r/KIT/
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh; K=$1; R=$L/r/$K; mkdir -p $R/cmp
exec 9> $L/W.lock; flock 9; exec 8> $L/heavy.lock; flock 8; exec 7> $L/G.lock; flock 7
for t in $S/wt_cb2 $S/wt_cb2_g; do cd $t; git checkout -q -f -- .; git clean -fdq rebuild tools ghidra_out; git checkout -q --detach origin/FullDecomp-C; done; cd $W; echo "base $(git log -1 --format=%h) $(date +%T)"
grep -v '^#' $2 | awk '{print $1}' | grep -vxFf <(awk '{print $1}' $R/out.txt 2>/dev/null; echo none) | sort -u > $R/all.txt; python3 $L/tools/rkpatch.py $R $3 > $R/patch || { echo "RK1 STOP patch list"; exit 1; }
[ -f $3/blocks/COMPILER_FLAGS.tsv ] && [ ${3##*/} = R4 ] && { python3 $L/tools/r4ce.py $K ${W}_g; [ -f $L/extra/$K/CATALOG_EDITS.tsv ] && python3 $L/tools/catflags.py $L/extra/$K/CATALOG_EDITS.tsv | wc -l; }
[ -f $R/more.patch ] && cat $R/more.patch >> $R/patch
git apply $R/patch || { echo "RK1 STOP apply"; exit 1; }
export HT=${W}_g; nice -n 10 python3 $L/tools/rk1.py $R/cmp $R $3 > $R/rk1.txt 2>&1; tail -3 $R/rk1.txt; git checkout -q -- .; git clean -fdq rebuild; echo "RK1 done $K $(date +%T)"
