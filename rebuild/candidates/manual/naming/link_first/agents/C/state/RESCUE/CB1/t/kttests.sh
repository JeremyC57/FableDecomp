#!/bin/bash
# kttests.sh KIT: the test files of the patch, applied on origin/FullDecomp-C, in $L/v12/ktt/KIT (tests and the catalog only; the kt trees of ktree.sh hold no tests)
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; K=${1:?}; D=$L/v12/ktt/$K; X=$L/pm/idx_ktt_$K; rm -rf "${L:?}/v12/ktt/${K:?}"; mkdir -p $D; export GIT_INDEX_FILE=$X
git read-tree origin/FullDecomp-C && git apply --cached $L/k/$K.patch || { echo "kttests: patch failed"; exit 1; }
git ls-files rebuild/tests rebuild/src/compiled rebuild/build_candidates.ps1 | git checkout-index --prefix=$D/ --stdin; rm -f $X; echo "kttests $K $(find $D/rebuild/tests -name '*_test.cpp' | wc -l) tests"
