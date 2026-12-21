#!/bin/bash
# gchain.sh KIT TAG : gate only (kit already built) under PB1's tree lock; log c_TAG.log
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; D=$S/p9_pb1
bash $D/tools/lock.sh bash $D/tools/gate_kits.sh $1 > $D/c_$2.log 2>&1
python3 $D/tools/hpcheck.py $1 >> $D/c_$2.log; echo CHAIN_DONE >> $D/c_$2.log
