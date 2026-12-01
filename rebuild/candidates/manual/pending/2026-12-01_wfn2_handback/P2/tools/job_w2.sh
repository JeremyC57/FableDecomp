#!/usr/bin/env bash
# job_w2.sh: serial chain (one heavy compile at a time): evidence probes for 0x007EEB20 / 0x007EB110 / 0x007EDCD0, the object census
# of the old-spelling co-emitters (0x0079EB30, 0x007D7EC0, 0x00815BA0, 0x007D7520), then runpair / strict / g569 for batch W2.
set -u
export S=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad; W=$S/w22/wfn2/P2; L=$W/work/job_w2.log
[ -e $S/LANDING_IN_PROGRESS ] && { echo "LANDING_IN_PROGRESS: refused" >> $L; exit 3; }
bash $W/tools/runpair481.sh W2 >> $L 2>&1
bash $W/tools/strictpair485.sh W2 >> $L 2>&1
bash $W/tools/g569.sh W2 >> $L 2>&1
echo GATES_DONE >> $L
bash $W/tools/census569.sh c1 00815ba0 007d7520 >> $L 2>&1
bash $W/tools/probe569.sh eeb2 007eeb20 $W/drafts/007eeb20_hdr.cpp >> $L 2>&1
bash $W/tools/probe569.sh b110 007eb110 $W/drafts/007eb110.cpp >> $L 2>&1
bash $W/tools/probe569.sh dcd0 007edcd0 $W/drafts/007edcd0_hdr.cpp >> $L 2>&1
echo JOB_W2_DONE >> $L
