#!/bin/bash
# run.sh <groupdir> <tag> : prep, grade, derive, census, meta, gates, link for one group (units.tsv present)
source $S/wine/env.sh >/dev/null 2>&1
T=$S/naming/tools; G=$1
rm -f $G/TESTPASS2; python3 $T/grp.py prep $G && $T/grade.sh $G && python3 $T/grp.py derive $G > $G/derive.log && python3 $T/census.py $G > $G/census.log && python3 $T/grp.py meta $G && $T/gates.sh $G $2 && $T/link.sh $G
tail -3 $G/derive.log; cat $G/census.log $G/moves.log | cut -c1-300; tail -2 $G/apply_table_dry.log; awk -F'\t' '{print $2,$3,$5,$6}' $G/PK.tsv | sort | uniq -c | sort -rn | head -5; cat $G/VT.tsv 2>/dev/null | cut -c1-200
