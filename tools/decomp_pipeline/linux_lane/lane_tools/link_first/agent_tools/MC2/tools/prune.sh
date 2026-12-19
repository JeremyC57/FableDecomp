#!/bin/bash
# prune.sh SRC : try dropping each #define; keep the drop when q2 still RELOCATION_MATCH
src=$1; cp $src prune_cur.cpp
for d in $(grep -o '^#define FABLE_[A-Z0-9_]*' $src | awk '{print $2}'); do
  grep -v "^#define $d\$" prune_cur.cpp > prune_try.cpp
  g=$(python3 tools/q2.py 007a56b0 prune_try.cpp '?FrameUpdate@CTCForcePushPower@@UAEXXZ' --len 1998 2>&1 | head -1 | cut -d' ' -f2)
  if [ "$g" = RELOCATION_MATCH ]; then cp prune_try.cpp prune_cur.cpp; echo "drop $d"; fi
done
