#!/usr/bin/env bash
# queue5_508.sh: NF508 serial heavy jobs: definer-link census objects (tcensus504: P4's 13 singleton namers, D8's 51 class namers),
# the RHP8-6 definer links for P4 and D8 (deflink506 expectation first, then deflink504), the D8 probe-table control (D8ctl: the
# derived slot-1 override dropped; its slot must turn DIFF).
: ${S:?}; W=$S/w22/agentNF519; cd $W; export S PYTHONDONTWRITEBYTECODE=1
bash tools/tcensus504.sh dlP4 $(cat work/dl_extra_P4.txt) > work/tc_dlP4.out 2>&1
bash tools/tcensus504.sh dlD8 $(cat work/dl_extra_D8.txt) > work/tc_dlD8.out 2>&1
DL_WATCH="CTBaseSingletonNoDefaultAlloc@VCDriveManager|CCountedPointer@VCDriveManager@@" DEFLINK_BATCHES=P4 bash tools/queue2_508.sh > work/q2_P4.out 2>&1
DL_WATCH="CLoadingMemoryFailureHandler|CFailedAllocationHandler" DEFLINK_BATCHES=D8 bash tools/queue2_508.sh > work/q2_D8.out 2>&1
bash tools/runpair489.sh D8ctl > work/runpair_D8ctl.out 2>&1
echo done > work/queue5.done
