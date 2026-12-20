#!/bin/bash
# dup.sh ADDR... : g1 line + duplicates.tsv lines whose objs or selfs contain ADDR
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/p9_cx1/env.sh
for a in "$@"; do echo "=== $a $(grep -P "^$a\t" $S/p9_cx1/cx1_g.tsv | cut -f2,5,6)"; echo "   map: $(grep -P "^$a\t" $S/p9_lf1/w/g1_evid.tsv | cut -f6,7,9,10)"
awk -F'\t' -v a=$a 'index(","$5",",","a",")||index(","$6",",","a","){print "   "$1" "$2" "$3" objs="$5" selfs="$6}' $LP/coffonly/duplicates.tsv | cut -c1-400; done
