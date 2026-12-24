#!/bin/bash
# restage.sh KIT: private test stage from k/KIT.patch
cd $L/headtree; k=$1; D=$L/sroot/codex_review/kits/$k; rm -rf $D; mkdir -p $D/stage; git apply --whitespace=nowarn $L/k/$k.patch || exit 1; for f in $(git status --porcelain -uall | cut -c4-); do mkdir -p $D/stage/$(dirname $f); cp $f $D/stage/$f; done; git status --porcelain -- rebuild/src/compiled | sed -n 's/.*_\([0-9a-f]\{8\}\)\.cpp$/\1/p' | sort > $D/rows.txt; git checkout -q -- .; git clean -fdq rebuild/include
