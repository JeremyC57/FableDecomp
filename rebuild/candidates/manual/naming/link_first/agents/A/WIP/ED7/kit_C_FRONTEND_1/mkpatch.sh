#!/bin/bash
# mkpatch.sh : edits.patch = st against the clean tree
cd $W; K=$L/kit_C_FRONTEND_1; rm -f $K/edits.patch; (cd $K/st; find rebuild/include rebuild/src/compiled rebuild/tests -type f) | sort | while read f; do [ -f $W/$f ] || { echo "NEW $f"; continue; }; git diff --no-index --no-color $f $K/st/$f | sed -e "s#^diff --git .*#diff --git a/$f b/$f#" -e "s#^+++ .*#+++ b/$f#" -e '/^index /d' >> $K/edits.patch; done; git apply --check $K/edits.patch && grep -c '^diff' $K/edits.patch
