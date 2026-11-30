#!/usr/bin/env bash
# queue1_506.sh: NF506 serial heavy jobs after C4: census C5 (ref_scan491), census C6 (the 4 TOO_MANY symbols, ref_scan505
# --no-hdr-waive --hdr-report, R497-4), the unscoped CEngineManager singleton census (tcensus504 cem, R505-1). Launch with nohup.
: ${S:?}; W=$S/w22/agentNF527; cd $W; export S PYTHONDONTWRITEBYTECODE=1
bash tools/census489.sh C5 300 > /dev/null 2>&1
bash tools/census505.sh C6 2000 --no-hdr-waive --hdr-report > /dev/null 2>&1
bash tools/tcensus504.sh cem $(cat work/tp_cem.txt) > work/tc_cem.out 2>&1
echo done > work/queue1.done
