#!/bin/bash
# inctests.sh INPUT: landed tests that #include a source the prepared kit changes and that the kit does not bring itself; each must be compiled with the KIT's source (not HEAD's) before the build. Last line INCTESTS n
I=$1; cd /home/user/FableDecomp; T=$(mktemp); for a in $(ls $I/src | grep -o '^[0-9a-f]\{8\}'); do echo "_$a.cpp"; done > $T; n=0
for f in $(grep -rlFf $T rebuild/tests | sort); do a=$(basename $f _test.cpp); a=${a: -8}; [ -f $I/tests/$a.cpp ] && continue; h=$(grep -oFf $T $f | sort -u | tr '\n' ' '); n=$((n+1)); echo "$a includes $h"; done; rm -f $T; echo "INCTESTS $n"
