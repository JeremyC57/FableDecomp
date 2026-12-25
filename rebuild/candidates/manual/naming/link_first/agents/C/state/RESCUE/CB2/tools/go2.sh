# go2.sh KIT : the build step of go.sh alone (bk.sh with pre6, then rk3), for a kit whose steps before the build passed and whose texts did not change since (a build killed by a restart)
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; T=$L/tools; K=$1; R=$L/r/$K
[ -z "$(find $R/e $R/inc -newer $R/b.patch \( -name '*.cpp' -o -name '*.h' \) | head -1)" ] || { echo "GO2 STOP: a text is newer than the patch, run go.sh"; exit 1; }
CB2_ENV=$L/e.sh bash $T/bk.sh $K $R/b_all.txt $R/b_ren.txt $R/b_pairs.tsv $R/b.patch > $L/bk_$K.out 2>&1
bash $T/rk3.sh $K; echo "GO done $K $(date +%T)"
