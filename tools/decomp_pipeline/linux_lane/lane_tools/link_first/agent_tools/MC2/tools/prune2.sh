#!/bin/bash
# prune2.sh SRC SKIPRE : like prune.sh, 150 s compile timeout, defines matching SKIPRE kept untried
src=$1; skip=$2; cp $src prune_cur.cpp
for d in $(grep -o '^#define FABLE_[A-Z0-9_]*' $src | awk '{print $2}' | grep -Ev "$skip"); do
  grep -v "^#define $d\$" prune_cur.cpp > prune_try.cpp
  g=$(timeout 150 python3 tools/q2.py 007a56b0 prune_try.cpp '?FrameUpdate@CTCForcePushPower@@UAEXXZ' --len 1998 2>&1 | head -1 | cut -d' ' -f2)
  pkill -f "cl.exe.*007a56b0" 2>/dev/null
  if [ "$g" = RELOCATION_MATCH ]; then cp prune_try.cpp prune_cur.cpp; echo "drop $d"; else echo "keep $d ($g)"; fi
done
