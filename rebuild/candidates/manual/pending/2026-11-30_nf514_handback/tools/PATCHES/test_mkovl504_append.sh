#!/usr/bin/env bash
# test_mkovl504_append.sh <mkovl504.py> <work dir> (NF507, item 6): the regression test for mkovl504's SELF_SYMBOLS append. A batch row
# with NO self_symbols.tsv line at HEAD (fixture: 0x00536B4F, the row file unchanged) and a SELF_SYMBOLS.tsv line must get that line in
# the overlay, as the landing appends it. The NF505 copy FAILS (it only replaces existing lines); NF506's fixed copy PASSES.
set -u; M=$1; T=$2; R=/home/user/FableDecomp; a=00536b4f
src=$(grep -B1 -A3 "Address = '$a'" $R/rebuild/build_candidates.ps1 | sed -n "s/.*Source = '\(.*\)'/\1/p" | tr -d "\r" | head -1)
mkdir -p $T/B/rows $T/O; echo $a > $T/B/rows.txt; cp $R/rebuild/src/compiled/$src $T/B/rows/$a.cpp
printf 'address\tsymbol\tgrade\tleaf\n%s\t?PLANTED_TEST_SYMBOL@@YAXXZ\tRELOCATION_MATCH\t?PLANTED_TEST_SYMBOL@@YAXXZ\n' $a > $T/B/SELF_SYMBOLS.tsv
grep -qP "^$a\t" $R/rebuild/oracles/self_symbols.tsv && { echo "FIXTURE_STALE: $a already has a line"; exit 2; }
PYTHONDONTWRITEBYTECODE=1 python3 $M $T/O - $T/B > $T/mkovl.log 2>&1
if grep -qP "^$a\t\?PLANTED_TEST_SYMBOL@@YAXXZ\t" $T/O/rebuild/oracles/self_symbols.tsv; then echo PASS; else echo FAIL; fi
