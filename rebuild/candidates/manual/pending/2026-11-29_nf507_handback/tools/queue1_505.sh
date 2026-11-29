#!/usr/bin/env bash
# queue1_505.sh: NF506 heavy jobs, serially (one at a time): E1 chain, V2 chain (scoped census flags, R497-4), the b2 census (22 rows),
# B2 chain, T3 chain. Locks and prechecks were taken in earlier calls. Launch with nohup after V1's chain is done.
: ${S:?}; W=$S/w22/agentNF507; cd $W; export S PYTHONDONTWRITEBYTECODE=1
python3 tools/namegate505.py V1 > work/ng_V1_redo.out 2>&1
bash tools/chain505.sh E1 300 > work/chain_E1.out 2>&1
CENSUS_FLAGS="--no-hdr-waive" bash tools/chain505.sh V2 300 > work/chain_V2.out 2>&1
bash tools/chain505.sh F2 300 > work/chain_F2.out 2>&1
bash tools/tcensus504.sh b2 $(cat work/b2_census.txt) > work/tc_b2.out 2>&1
bash tools/chainB2_505.sh > work/chain_B2.out 2>&1
bash tools/chainT3_505.sh > work/chain_T3.out 2>&1
CENSUS_FLAGS="--no-hdr-waive" bash tools/chain505.sh HS 300 > work/chain_HS.out 2>&1
echo done > work/queue1.done
