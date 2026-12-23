#!/bin/bash
# stopbuild.sh KDIR : stop my own build of KDIR (full.sh/full2.sh/after.sh tree) and bring wt2 back to a clean FullDecomp commit
[ -n "$1" ] || { echo "usage: stopbuild.sh KDIR"; exit 1; }
source LANEROOT/p9_b7/env2; B=LANEROOT/p9_b7
kids(){ local c; for c in $(pgrep -P $1); do kids $c; done; echo $1; }
for p in $(pgrep -f "tools2/(full|full2|after|redo).sh $1 "); do kill $(kids $p) 2>/dev/null; done; sleep 2
cd $W || exit 1; git log -1 --format=%s | grep -q THROWAWAY && git reset -q --soft HEAD~1; git reset -q --hard; git clean -fdq -- rebuild ghidra_out docs tools naming; git status --short | head -3; git log -1 --format='%h %s' | cut -c1-120
