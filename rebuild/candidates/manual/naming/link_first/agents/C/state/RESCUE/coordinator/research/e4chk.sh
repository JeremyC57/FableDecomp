#!/bin/bash
# e4chk.sh KIT : rows and headers of A's kit KIT (its claim lines) against our built kits, drafts and row lists that have not landed
cd $S/wt_coord; T=$(mktemp); H=$(mktemp)
grep "$1" rebuild/candidates/manual/COORDINATION_CLAIMS.tsv | awk -F'\t' '$2=="A"{print $3}' | tr ',' '\n' > $T.all
grep -E '^0[01][0-9a-f]{6}$' $T.all | sort -u > $T; grep -oE '[A-Za-z0-9_]+\.h' $T.all | sort -u > $H
echo "$1 rows $(wc -l < $T) headers $(tr '\n' ' ' < $H)"
git log --format=%s | grep -oE "LF kit C_\w+" | awk '{print $3}' | sort -u > $T.landed
find $S/lanes/CB[1-4] $S/codex_review/kits -maxdepth 5 \( -name rows.txt -o -name "*.rows" -o -name "*.lst" -o -name KIT.tsv \) 2>/dev/null | grep -vE "/r2s/|/ht/|kit_tests" | while read f; do
 k=$(echo "$f" | grep -oE "C_[A-Z0-9_]+" | tail -1); k=${k%_}; [ -n "$k" ] && grep -qx "$k" $T.landed && continue
 n=$(grep -oE "\b0[01][0-9a-f]{6}\b" "$f" 2>/dev/null | sort -u | comm -12 - $T | tr '\n' ' '); [ -n "$n" ] && echo "ROWS ${f#$S/}: $n"; done | cut -c1-260
for h in $(cat $H); do for d in $S/codex_review/kits/*/stage $S/lanes/CB4/in/*/hdr $S/lanes/CB2/r/*/hdr $S/lanes/CB1/v12/*/inc; do [ -d "$d" ] || continue; k=$(echo "$d" | grep -oE "C_[A-Z0-9_]+" | tail -1); [ -n "$k" ] && grep -qx "$k" $T.landed && continue; find $d -name "$h" | sed "s#$S/#HDR #"; done; done
rm -f $T $T.all $T.landed $H
