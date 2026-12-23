#!/bin/bash
# unhold.sh KDIR.. : waits until the queued build has started and ended well, then removes HOLD (never sets a build result itself)
cd LANEROOT/p9_b4
for k in "$@"; do ( while [ -f $k/GO ] || ! grep -q CHAIN_END $k/bt.out; do sleep 5; done; grep -q BUILD_OK $k/bt.out && ! grep -q RESIDUAL_STOP $k/bt.out && rm -f $k/HOLD && echo "$k free $(date +%T)" >> unhold.out ) & done; wait
