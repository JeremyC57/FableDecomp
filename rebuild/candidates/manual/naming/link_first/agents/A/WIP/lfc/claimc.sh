#!/bin/bash
# claimc.sh COMMIT..: claims of C in these commits; rows still locked for the ended editors ED1..ED4 are released, any other lock is only reported.
S=${S:?}; cd $S/wt_coord
for c in "$@"; do L=$(git show "$c" | grep '^+[^+]' | grep -P '\tclaimed'); echo "$L" | cut -c1-600
 for a in $(echo "$L" | grep -oiE '\b(0x)?0[01][0-9a-f]{6}\b' | sed 's/0x//I' | tr A-F a-f | sort -u); do for f in $(grep -lix "$a" $S/p7_inflight/*.txt); do case $(basename $f) in ED[1-4].txt) sed -i "/^$a\$/Id" $f; echo "released $a $(basename $f)";; *) echo "HELD $a $(basename $f)";; esac; done; done; done
