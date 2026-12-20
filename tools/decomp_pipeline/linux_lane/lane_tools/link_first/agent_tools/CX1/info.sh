#!/bin/bash
# info.sh ADDR... : target spelling, self, definers (sel/size, referenced-by-own-leaf?), retail callers count, row file
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/p9_cx1/env.sh
for a in "$@"; do
 s=$(awk -F'\t' -v a=$a '$1==a{print $9}' $S/p9_cx1/w/rank.tsv); self=$(awk -F'\t' -v a=$a '$1==a{print $8}' $S/p9_cx1/w/rank.tsv)
 echo "=== $a  $s   (self $self)"
 grep -F "	$s	" $LP/coff.tsv | awk -F'\t' -v s="$s" '$3==s && ($2=="D"||$2=="R"){print "   ",$1,$2,$5,$6,$7}' | sort -u | head -20
 ls $W/rebuild/src/compiled/00/${a:2:2}/*_$a.cpp 2>/dev/null | sed 's/^/    /'
done
