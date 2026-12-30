#!/bin/bash
# stagediff.sh KIT INPUT README_ACCEPTED: built stage against the accepted input
S=SCRATCH; K=$S/codex_review/kits/$1; I=$2; n=0
for d in src tests; do for f in $(find $K/stage/rebuild/$d -name '*.cpp'); do a=$(basename $f .cpp | grep -oE '[0-9a-f]{8}(_test)?$' | cut -c1-8); i=$(ls $I/$d/$a*.cpp 2>/dev/null | head -1); [ -z "$i" ] && { echo "NOT IN INPUT $d $a"; continue; }; n=$((n+1)); cmp -s <(tr -d '\r' < $i) <(tr -d '\r' < $f) || { echo "DIFF $d $a"; diff <(tr -d '\r' < $i) <(tr -d '\r' < $f) | grep '^[<>]' | cut -c1-220 | head -6; }; done; done
for h in $(find $K/stage/rebuild/include -name '*.h' 2>/dev/null); do i=$(ls $I/hdr/$(basename $h) $I/hdr/*/$(basename $h) 2>/dev/null | head -1); [ -z "$i" ] && echo "NO INPUT HEADER $(basename $h)" || cmp -s <(tr -d '\r' <$h) <(tr -d '\r' <$i) || echo "HDR DIFF $(basename $h)"; done
echo "compared $n"; bash $S/lanes/CB1/t/stagesha.sh $1 2>/dev/null; python3 $S/swarm/tool/inlctl.py $1 | tail -1; grep -c 'Queue subject' $K/README.md; tail -1 $K/logs/exe.txt
