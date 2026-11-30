#!/usr/bin/env bash
# queue1_507.sh: NF507 serial heavy jobs (one at a time): sandbox refresh, tracker copy + base run, then the gate chains
# Q1 (F506-1 caller wave), V5 (rerun on today's tree, scoped old-spelling census flag), P3 (F506-4 pilot), DT (destructor pilot).
# Locks and prechecks were taken in an earlier call. Launch with nohup.
: ${S:?}; W=$S/w22/agentNF516; cd $W; export S PYTHONDONTWRITEBYTECODE=1; CLEAN=/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py
python3 $CLEAN $W $W/work/rsroot/rebuild/oracles $W/work/trk/rebuild/oracles > work/refresh.log 2>&1
bash tools/setup489.sh >> work/refresh.log 2>&1
python3 tracker/mkns502.py tracker/ns507.py >> work/refresh.log 2>&1
python3 $CLEAN $W $W/work/trk_base0 > /dev/null 2>&1; bash tracker/run_trk.sh base0 "" $W/tracker/ns507.py
python3 tools/origcheck506.py Q1 V5 P3 DT > work/origcheck_q1.txt 2>&1
for b in ${Q_BATCHES:-Q1 V5 P3 DT}; do
  case $b in
    V5) CENSUS_FLAGS="--no-hdr-waive" bash tools/chain505.sh $b 300 > work/chain_$b.out 2>&1;;
    P3) bash tools/chainD_506.sh $b > work/chain_$b.out 2>&1;;
    *)  bash tools/chain505.sh $b 300 > work/chain_$b.out 2>&1;;
  esac
done
echo done > work/queue1.done
