#!/bin/bash
# gd_gate.sh KIT : place the kit in FABLE_ROOT (reset to the fetched branch tip = the kit's base) under $FABLE_PENDING/KIT and run the shared
# landing gate (the kit's land_check.sh). Log: $FABLE_P5_WORK/gate/KIT.log. Exit 3 + HEAD_MOVED when the tip moved since the build.
source "$(dirname "$0")/../p5env.sh"; KIT=$1; OUT=$FABLE_KITS_OUT/$KIT; B=$FABLE_P5_WORK/kitwork/$KIT/BASE
p5_reset; p5_compiler
# (P3, PLAN6) a moved tip needs no rebuild when the commits since BASE touch none of the kit's staged paths and no shared header that a
# staged file names in an #include: BASE moves to the tip (the gate applies the kit to that tip and checks everything anyway).
N=$(git rev-parse --short=10 HEAD)
if [ "$N" != "$(cat $B)" ]; then
  ch=$(git diff --name-only $(cat $B) $N) || { echo "HEAD_MOVED $N v $(cat $B): base not in history, rebuild the kit"; exit 3; }
  ov=$(echo "$ch" | grep -F -x -f <(cut -f1 $OUT/FILES.tsv | tail -n +2))
  for h in $(echo "$ch" | grep '^rebuild/include/'); do grep -rlF "${h#rebuild/include/}" $OUT/stage >/dev/null 2>&1 && ov="$ov $h"; done
  [ -z "$ov" ] || { echo "HEAD_MOVED $N v $(cat $B): staged path or included header changed ($(echo $ov | cut -c1-200)): rebuild the kit"; exit 3; }
  echo "BASE $(cat $B) -> $N (no staged path or directly included header changed)"; echo $N > $B
fi
D=$FABLE_PENDING/$KIT; rm -rf $D; mkdir -p $(dirname $D); cp -r $OUT $D
O=$FABLE_P5_WORK/gate/$KIT; mkdir -p $FABLE_P5_WORK/gate; rm -rf $O $O.log
{ echo "FABLE_ROOT=$FABLE_ROOT GATED_AT=$(git rev-parse --short=10 HEAD)"; df -h / | tail -1; nice -n 5 bash $D/land_check.sh $O; } > $O.log 2>&1
echo "rc=$?"; tail -3 $O.log
