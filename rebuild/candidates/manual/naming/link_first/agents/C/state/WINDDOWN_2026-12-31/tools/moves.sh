#!/bin/bash
# moves.sh KIT: EXPECTED_MOVES.tsv from the MOVE lines of the pre-check
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=$1
{ printf 'address\tfrom\tto\n'; grep "^MOVE" $L/$N.precheck.log | awk -F'\t' '{print $2"\t"$3"\t"$5}'; } > $L/v12/mv_$N.tsv
n=$(grep -o "^moves [0-9]*" $L/$N.precheck.log | tail -1 | cut -d' ' -f2); [ "$n" = $(($(wc -l < $L/v12/mv_$N.tsv)-1)) ] || { echo "MOVE lines incomplete $n"; exit 1; }
diff $KITS/$N/EXPECTED_MOVES.tsv $L/v12/mv_$N.tsv; cp $L/v12/mv_$N.tsv $KITS/$N/EXPECTED_MOVES.tsv; echo "moves $n written"
