#!/usr/bin/env bash
# queue2_506.sh: NF506 serial heavy jobs: sandbox refresh (oracles + catalog from HEAD now), tracker base rerun, then the gate chains
# V3, V4, V5 (scoped census flags, R497-4), D1, F2. Locks and prechecks were taken in earlier calls. Launch with nohup.
: ${S:?}; W=$S/w22/agentNF516; cd $W; export S PYTHONDONTWRITEBYTECODE=1; CLEAN=/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py
python3 $CLEAN $W $W/work/rsroot/rebuild/oracles $W/work/trk/rebuild/oracles > work/refresh.log 2>&1
bash tools/setup489.sh >> work/refresh.log 2>&1
python3 tracker/mkns502.py tracker/ns507.py
python3 $CLEAN $W $W/work/trk_base0 > /dev/null; bash tracker/run_trk.sh base0 "" $W/tracker/ns507.py
python3 tools/origcheck506.py V3 V4 V5 D1 F2 > work/origcheck_q2.txt 2>&1
for b in ${Q2_BATCHES:-V3 V4 V5 D1 F2}; do
  case $b in
    V5) CENSUS_FLAGS="--no-hdr-waive" bash tools/chain505.sh $b 300 > work/chain_$b.out 2>&1;;
    D*) bash tools/chainD_506.sh $b > work/chain_$b.out 2>&1;;
    F*) bash tools/chainF2_506.sh $b > work/chain_$b.out 2>&1;;
    *)  bash tools/chain505.sh $b 300 > work/chain_$b.out 2>&1;;
  esac
done
echo done > work/queue2.done
