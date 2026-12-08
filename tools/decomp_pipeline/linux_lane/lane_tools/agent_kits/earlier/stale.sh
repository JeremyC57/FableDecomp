#!/bin/bash
# stale.sh <run>: orig/ v the repo's current rows (land_check stage 3's file check, run by hand since the claim stage stops pre first)
R=$1; for f in $R/orig/*.cpp; do b=$(basename $f .cpp); case $b in *_test) a=${b%_test}; g=$(find /home/user/FableDecomp/rebuild/tests -name "*_${a}_test.cpp" | head -1);; *) g=$(find /home/user/FableDecomp/rebuild/src/compiled -name "*_$b.cpp" | head -1);; esac
 if cmp -s $f "$g"; then echo "same $b"; else echo "STALE $b ($g)"; fi; done
