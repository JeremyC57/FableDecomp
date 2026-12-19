source $S/p1/env.sh
P=$S/wt_p1/tools/decomp_pipeline/linux_lane/lane_tools/pipeline5
for o in P1 P2 P3 CODEX; do
  export FABLE_LANE=$o; R=$S/link_chunk/runs/$o
  echo "== $o prove_r $(date +%T)"; nice -n 10 python3 $P/pipeline.py $R prove_r 2>&1 | tail -3
  echo "== $o prove $(date +%T)"; nice -n 10 python3 $P/pipeline.py $R prove 2>&1 | tail -200
  python3 $P/pipeline.py $R report > /dev/null 2>&1
done
echo PROVE_ALL_END $(date +%T)
