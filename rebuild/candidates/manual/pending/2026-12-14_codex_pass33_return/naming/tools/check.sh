#!/bin/bash
# check.sh gNN : final look at a group's notes before the hand-back
N=$S/naming/$1/notes; G=$S/naming/$1
echo "rows $(($(wc -l < $N/GATES.tsv)-1)); files $(($(wc -l < $N/FILES.tsv)-1)); dropped $(($(wc -l < $N/DROPPED.tsv)-1)); forms: $(cut -f2,3 $N/FORMS.tsv | tail -n +2 | sort | uniq -c | tr '\n' ';')"
echo "A0x lines: self $(grep -c 'A0x' $N/SELF_SYMBOLS.tsv) table $(grep -c 'A0x' $N/TABLE_CHANGES.tsv)"; grep -h 'A0x' $N/SELF_SYMBOLS.tsv $N/TABLE_CHANGES.tsv | grep -o '?A0x[0-9a-f]*' | sort | uniq -c | head -5
awk -F'\t' 'NR>1 && ($2!~/MATCH/ || $3!="PASS" || $6!="SAME"){print "BAD ROW",$0}' $N/GATES.tsv | cut -c1-200
echo "tracker bad: $(wc -l < $G/TRACKER_BAD.txt); $(tail -1 $G/apply_table_dry.log); $(cat $G/LINK.txt | cut -c1-120)"
tail -n +2 $N/EXPECTED_MOVES.tsv | cut -f2,3 | sort | uniq -c | sort -rn | head -8
tail -n +2 $N/DROPPED.tsv | cut -f3 | cut -d: -f1 | sort | uniq -c
grep -c . $N/CATALOG.tsv $N/DESCRIPTIVE.tsv $N/RELABEL.tsv | sed "s|$N/||" | tr '\n' ' '; echo; find $N -size +400k | head -3; grep -lE '\b[0-9a-fA-F]{64,}\b' $N/* | head -3
