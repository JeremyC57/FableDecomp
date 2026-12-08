#!/bin/bash
# comb.sh <out dir> <run>...: a combined run (rows, SELF_SYMBOLS, TABLE_CHANGES, DERIVED_TABLE_CHANGES, relabel) for trksim2 cumulative moves
O=$1; shift; rm -rf $O; mkdir -p $O/rows; : > $O/rows.txt
for f in SELF_SYMBOLS.tsv TABLE_CHANGES.tsv DERIVED_TABLE_CHANGES.tsv; do h=0; for r in "$@"; do [ -s $r/$f ] || continue; if [ $h = 0 ]; then head -1 $r/$f > $O/$f; h=1; fi; tail -n +2 $r/$f >> $O/$f; done; done
for r in "$@"; do cat $r/rows.txt >> $O/rows.txt; cp $r/rows/*.cpp $O/rows/; [ -s $r/relabel.tsv ] && cat $r/relabel.tsv >> $O/relabel.tsv; done; true
