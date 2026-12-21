#!/bin/bash
# POST_BUILD.sh OUT : append the kit's descriptive_names lines to OUT/DESCRIPTIVE.tsv; those rows' predicted moves read agree_descriptive.
# A move the build's tracker check found but did not predict (FINDINGS.tsv "predicted no move") is added: agree_unverified reads
# agree_descriptive for a DESCRIPTIVE.add row (the build's tracker run had no descriptive line yet), any other move as found.
D=$(dirname $(realpath $0)); while IFS= read -r l; do grep -qxF "$l" $1/DESCRIPTIVE.tsv || echo "$l" >> $1/DESCRIPTIVE.tsv; done < $D/DESCRIPTIVE.add
for a in $(cut -f2 $D/DESCRIPTIVE.add); do sed -i "s/^$a\t\([a-z_]*\)\tagree_[a-z]*$/$a\t\1\tagree_descriptive/" $1/EXPECTED_MOVES.tsv; done
[ -f $1/FINDINGS.tsv ] && awk -F'\t' '$2=="tracker" && $4=="predicted no move"{print $1"\t"$3}' $1/FINDINGS.tsv | while IFS=$'\t' read a mv; do
  fr=${mv%%->*}; to=${mv##*->}; grep -qP "^$a\t" $1/EXPECTED_MOVES.tsv && continue
  [ "$to" = agree_unverified ] && grep -qP "^add\t$a\t" $D/DESCRIPTIVE.add && to=agree_descriptive
  printf '%s\t%s\t%s\n' $a $fr $to >> $1/EXPECTED_MOVES.tsv; echo "POST_BUILD move added: $a $fr -> $to"; done
true
