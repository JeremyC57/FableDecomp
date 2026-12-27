# after.sh KIT : the checks after PRE6 OK, one after the other; every output in r/KIT/chk/NAME.txt with an end line "== rc N"; then mkchecks.py KIT writes r/KIT/chk/checks.txt for the README
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=$1; R=$L/r/$K; C=$R/chk; rm -rf "${R:?}/chk"; mkdir -p $C
run(){ n=$1; shift; nice -n 12 "$@" > $C/$n.txt 2>&1; echo "== rc $?" >> $C/$n.txt; echo "$n: $(tail -2 $C/$n.txt | head -1 | cut -c1-200) $(tail -1 $C/$n.txt)"; }
run callkit bash $L/tools/callkit2.sh $K
run sigchk bash $L/tools/sigchk.sh $K
run pdbacc bash -c "(. $L/e_g.sh; export L; cd $S/wt_cb2_g; python3 $L/tools/pdbacc.py $K)"
run retire bash $L/r/prekit.sh $K
run newhdr bash -c "(. $L/e_g.sh; cd $S/wt_cb2_g; python3 $L/tools/newhdr.py $K)"
run lm bash -c "(. $L/e_g.sh; cd $S/wt_cb2_g; python3 $S/wt_cb2_g/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/local_models.py $S/codex_review/kits/$K)"
run access bash $L/r/acc.sh $K
n=$(find $S/codex_review/kits/$K/stage/rebuild/src/compiled -name '*.cpp' | wc -l); S=$S run stagecheck bash $S/research/stagecheck.sh $K $n
echo "AFTER DONE $K $(date +%T)"
