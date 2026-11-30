#!/usr/bin/env bash
# queue_dlP6.sh (NF515): P6's definer-link census objects (tcensus504 over the 16 singleton / CDriveManager namers), then deflink506
# (inputs + R504-8 expectation stated first) and deflink504 (HEAD v new link, planted copy). Serial; launch with nohup.
: ${S:?}; W=$S/w22/agentNF527; cd $W; export S PYTHONDONTWRITEBYTECODE=1
bash tools/tcensus504.sh dlP6 $(cat work/dl_extra_P6.txt) > work/tc_dlP6.out 2>&1
DL_WATCH="CTBaseSingletonNoDefaultAlloc@VCDriveManager|CCountedPointer@VCDriveManager@@|DriveManager@@3" DEFLINK_BATCHES=P6 bash tools/queue2_508.sh > work/q2_P6.out 2>&1
echo done > work/queue_dlP6.done
