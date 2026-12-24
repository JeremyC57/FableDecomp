#!/bin/bash
export MW=$W; export W=$L/headtree FABLE_ROOT=$L/headtree FABLE_REPO=$L/headtree; cd $W
for k in "$@"; do git diff --quiet || { echo dirty; exit 1; }; git apply --whitespace=nowarn $L/k/$k.patch || exit 1; echo "== $k"; mkdir -p $L/k/$k; [ -f $L/k/$k/HAND.tsv ] && cp $L/k/$k/HAND.tsv $L/k/$k.HAND.prev; nice python3 $L/t/mkhand.py $L/k/$k 2>&1 | grep -v "note: name" | cut -c1-260; git checkout -q -- .; git clean -fdq rebuild/include; done
