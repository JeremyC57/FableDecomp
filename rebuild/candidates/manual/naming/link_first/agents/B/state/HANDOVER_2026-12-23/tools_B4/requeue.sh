#!/bin/bash
# requeue.sh KDIR : new build wanted: HOLD first, then the old marks go, then GO (so that the check loop never takes the old build)
cd LANEROOT/p9_b4; [ -f $1/HOLD ] || echo "waits: new build" > $1/HOLD; rm -f $1/GATED; [ -f $1/post.log ] && mv $1/post.log $1/post_old.log; touch $1/GO
