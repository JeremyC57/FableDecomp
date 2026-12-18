#!/bin/bash
# gd_gate.sh KIT : place the kit in FABLE_ROOT (reset to the fetched branch tip = the kit's base) under $FABLE_PENDING/KIT and run the shared
# landing gate (the kit's land_check.sh). Log: $FABLE_P5_WORK/gate/KIT.log. Exit 3 + HEAD_MOVED when the tip moved since the build.
source "$(dirname "$0")/../p5env.sh"; KIT=$1; OUT=$FABLE_KITS_OUT/$KIT; B=$FABLE_P5_WORK/kitwork/$KIT/BASE
p5_reset; p5_compiler
[ "$(git rev-parse --short=10 HEAD)" = "$(cat $B)" ] || { echo "HEAD_MOVED $(git rev-parse --short=10 HEAD) v $(cat $B): rebuild the kit"; exit 3; }
D=$FABLE_PENDING/$KIT; rm -rf $D; mkdir -p $(dirname $D); cp -r $OUT $D
O=$FABLE_P5_WORK/gate/$KIT; mkdir -p $FABLE_P5_WORK/gate; rm -rf $O $O.log
{ echo "FABLE_ROOT=$FABLE_ROOT GATED_AT=$(git rev-parse --short=10 HEAD)"; df -h / | tail -1; nice -n 5 bash $D/land_check.sh $O; } > $O.log 2>&1
echo "rc=$?"; tail -3 $O.log
